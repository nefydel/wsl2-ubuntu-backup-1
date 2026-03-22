from discord import app_commands, Interaction, Embed
from discord.ext import commands
from utils import load_player, save_player
from views import ConfirmOverwrite
from player import Player

class Sudo(commands.Cog):
    # Provides superuser commands for managing metadata.
    # Attributes:
    #     bot (commands.Bot): The Discord bot instance.
    #     commands (dict): A mapping of command names to their handler methods.
    # Methods:
    #     sudo(interaction: Interaction, cmd: str):
    #         Handles the `/sudo` command, allowing privileged actions such as registering a user.
    #     handle_register(interaction: Interaction):
    #         Registers a user or prompts for confirmation to overwrite existing registration.
    
    def __init__(self, bot: commands.Bot):
        self.bot = bot
        self.commands = {
            "register": self.handle_register
        }

    @app_commands.command(name="sudo", description="run a `super user do` command")
    @app_commands.describe(cmd="command")
    @app_commands.choices(cmd=[
        app_commands.Choice(name="register", value="register")
    ])
    async def sudo(self, interaction: Interaction, cmd: str):
        if cmd in self.commands:
            await self.commands[cmd](interaction)

    # === Commands === #
    async def handle_register(self, interaction: Interaction):
        # Registers the user who invoked the command.
        # If the user is already registered, prompts for confirmation to overwrite existing data.
        # Saves the new or updated player data to the database.
        # Sends an ephemeral message confirming the registration or cancellation.
        # Parameters:
        #     interaction (Interaction): The interaction object representing the command invocation.
        # Returns:
        #     None
        # Example:
        #     User invokes `/sudo register`
        #     If not registered, user is registered and a confirmation message is sent.
        #     If already registered, user is prompted to confirm overwriting existing data.
        #     If confirmed, existing data is overwritten and a confirmation message is sent.
        #     If not confirmed, no changes are made and a cancellation message is sent.
        user_id = interaction.user.id
        existing_player = load_player(user_id)

        if existing_player:
            view = ConfirmOverwrite(user_id=user_id)

            overwrite_embed = Embed(
                title="Overwrite Memory? 🔥✍️",
                description=(
                    f"The user **`{interaction.user.display_name}`** is already registered in the guild.\n"
                    "Do you want to overwrite the guild's memory of this user?\n"
                    "-# *This will reset all your progress and remove uploaded dungeons.*"
                    ),
                color=0xFF4500
                )

            await interaction.response.send_message(
                embed=overwrite_embed,
                view=view,
                ephemeral=True
            )
            await view.wait()

            if view.confirmed:
                save_player(Player(interaction.user).to_dict())
            else:
                return
        else:
            save_player(Player(interaction.user).to_dict())
            register_embed = Embed(
                title="📜 Registration Complete 🪶",
                description=(
                    f"> Brave Outsider, **{interaction.user.display_name}**, has been etched into the Dragon’s Den Database™.\n"
                    f"-# **Registry Address Code:** `0x{interaction.user.id:016X}`"
                ),
                color=0x4682B4
            )
            register_embed.set_thumbnail(url=interaction.user.display_avatar.url)
            await interaction.response.send_message(embed=register_embed)
            
async def setup(bot: commands.Bot):
    await bot.add_cog(Sudo(bot))