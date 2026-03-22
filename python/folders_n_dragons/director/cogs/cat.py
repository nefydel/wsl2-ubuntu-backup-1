from discord import app_commands, Interaction
from discord.ext import commands
from utils import is_registered, load_player

class Cat(commands.Cog):
    def __init__(self, bot: commands.Bot):
        self.bot = bot

    @app_commands.command(name="cat", description="Read scrolls, signs, or your own stats")
    @app_commands.describe(file="text-based file", public="Show to everyone?")
    @app_commands.choices(file=[
        app_commands.Choice(name="inventory", value="inventory")
    ])
    async def cat(self, interaction: Interaction, file: str, public: bool = False):
        # Reads and displays text-based files such as inventory or dungeon info.
        # If the user is not registered, sends an ephemeral error message.
        # Parameters:
        #     interaction (Interaction): The interaction object representing the command invocation.
        #     file (str): The type of file to read (e.g., "inventory
        #     public (bool): Whether to show the output to everyone or just the user.
        # Returns:
        #     None
        # Example:
        #     User invokes `/cat inventory`
        #     If not registered, user receives an ephemeral error message.
        #     If successful, the requested file content is displayed either publicly or
        #     ephemerally based on the `public` parameter.

        if not await is_registered(interaction):
            return

        player_data = load_player(interaction.user.id)
        if not player_data:
            await interaction.response.send_message("❌ Player data not found.", ephemeral=True)
            return

        if file == "inventory":
            inventory = player_data.get("inventory", {})
            await interaction.response.send_message(f"🧰 Inventory: {inventory}", ephemeral=not public)

async def setup(bot: commands.Bot):
    await bot.add_cog(Cat(bot))