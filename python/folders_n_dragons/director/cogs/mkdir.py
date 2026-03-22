from discord import app_commands, Interaction, Attachment, Embed
from discord.ext import commands
from utils import is_registered, load_player, save_player
from json import dump
from hashlib import sha256
from zipfile import ZipFile
from os import path, makedirs, remove
from pathlib import Path
from dungeon import Dungeon
import game_state

class Mkdir(commands.Cog):
    def __init__(self, bot: commands.Bot):
        self.bot = bot

    @app_commands.command(name="mkdir", description="Upload a new dungeon")
    @app_commands.describe(file="Dungeon file (zip format)", filename="Dungeon name")
    async def mkdir(self, interaction: Interaction, file: Attachment, filename: str | None = None):
        # Uploads a new dungeon in zip format, extracts it, and saves its metadata.
        # If the user is not registered, sends an ephemeral error message.
        # Parameters:
        #     interaction (Interaction): The interaction object representing the command invocation.
        #     file (app_commands.Attachment): The uploaded dungeon file in zip format.
        #     filename (str | None): Optional name for the dungeon; defaults to the uploaded
        #         file's name if not provided.
        # Returns:
        #     None
        # Example:
        #     User invokes `/mkdir` with a zip file.
        #     If not registered, user receives an ephemeral error message.
        #     If the file is not a zip, user receives an ephemeral error message.
        #     If successful, the dungeon is extracted, metadata is saved, and user receives
        #     an ephemeral confirmation message with the dungeon's unique hash code.

        if not await is_registered(interaction):
            return

        player_data = load_player(interaction.user.id)
        filename = filename or file.filename

        if not file.filename.lower().endswith(".zip"):
            await interaction.response.send_message("🗃️ Only `.zip` files are supported.", ephemeral=True)
            return

        file_bytes = await file.read()
        hash_id = sha256(file_bytes).hexdigest()

        dungeon_exists_embed = Embed(
            title="🐦‍🔥 Dungeon Already Exists ❤️‍🔥",
            description=(
                f"The dungeon `{file.filename}` is already guarded in the Dragon's Den Database™.\n"
                f"-# **Dungeon Address Code:** `{hash_id}`"
            ),
            color=0xFF4500
        )

        if path.exists(path.join("dungeons", hash_id)):
            await interaction.response.send_message(embed=dungeon_exists_embed, ephemeral=True)
            return

        temp_path = f"./temp_{hash_id}.zip"
        with open(temp_path, "wb") as f:
            f.write(file_bytes)

        extract_root = path.join("dungeons", hash_id)
        makedirs(extract_root, exist_ok=True)
        with ZipFile(temp_path, "r") as zip_ref:
            zip_ref.extractall(extract_root)
        remove(temp_path)

        metadata = {
            "dungeon_name": filename,
            "hash": hash_id,
            "uploader": str(interaction.user.id)
        }
        info_path = path.join(extract_root, "dungeon.info")
        with open(info_path, "w") as f:
            dump(metadata, f, indent=2)

        dungeon = Dungeon(hash_id, extract_root)
        game_state.dungeons[hash_id] = dungeon

        dungeons = player_data.get("dungeons", [])
        if hash_id not in dungeons:
            dungeons.append(hash_id)
            player_data["dungeons"] = dungeons
            save_player(player_data)

        await interaction.response.send_message(
            f"🐉 Uploaded dungeon **{file.filename}** into the Dragon's Den Database™\n"
            f"> The Dragon bestowed it the dungeon address code:\n\t`{hash_id}`",
            ephemeral=True
        )

async def setup(bot: commands.Bot):
    await bot.add_cog(Mkdir(bot))