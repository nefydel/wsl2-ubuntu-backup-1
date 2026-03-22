from asyncio import run
from os import getenv, listdir
from discord import Intents
from discord.ext import commands
from dotenv import load_dotenv
from game_state import load_dungeons_from_disk

async def main():
    # ========== Setup ========== #
    load_dotenv()
    TOKEN = getenv("TOKEN")
    intents = Intents.default()
    intents.message_content = True
    bot = commands.Bot(command_prefix=None, intents=intents)
    load_dungeons_from_disk()

    # ========== Load Cogs ========== #
    for filename in listdir("./cogs"):
        if filename.endswith(".py"):
            await bot.load_extension(f"cogs.{filename[:-3]}")
    await bot.start(TOKEN)

    # ========== Run Bot ========== #
run(main())