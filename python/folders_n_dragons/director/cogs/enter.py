from discord import app_commands, Interaction, Embed
from discord.ext import commands
from player import Player
from pathlib import Path
import game_state

class Enter(commands.Cog):
    def __init__(self, bot: commands.Bot):
        self.bot = bot

    @app_commands.command(name="enter", description="Enter a dungeon")
    @app_commands.describe(dungeon_id="Dungeon ID")
    async def enter(self, interaction: Interaction, dungeon_id: str):
        dungeon = game_state.dungeons.get(dungeon_id)

        if not dungeon:
            folder = Path("dungeons") / dungeon_id
            if folder.exists() and folder.is_dir():
                dungeon = game_state.load_dungeon_from_disk(dungeon_id)
            if not dungeon:
                dungeon_not_found_embed = Embed(
                    title="🧭 Dungeon Not Found 🐲❓",
                    description=(
                        f"No dungeon could be found at the Dragon’s Den Database™ "
                        f"with that address code.\n"
                        f"-# **Tip:** Check that the dungeon ID is correct or ask the uploader for the code."
                        ),
                    color=0x8B0000
                    )
                await interaction.response.send_message(embed=dungeon_not_found_embed, ephemeral=True)
                return
            
        player = game_state.players.get(interaction.user.id)
        if not player:
            player = Player(interaction.user)
            game_state.players[interaction.user.id] = player

        player.join_dungeon(dungeon_id)

        dungeon_enter_embed = Embed(
            title=f"🦹 {interaction.user.display_name} enters {dungeon.display_name.split(".")[0]} 🐉🏯",
            description=(
                f"-# **Dungeon Address Code:** `{dungeon.id}`\n"
                f"May the spirits (and loot) be on your side… 🍀"
            ),
            color=0x228B22
        )

        await interaction.response.send_message(embed=dungeon_enter_embed)

async def setup(bot: commands.Bot):
    await bot.add_cog(Enter(bot))