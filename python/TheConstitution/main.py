import discord
from discord.ext import commands
import os
from dotenv import load_dotenv

# 1. Load env BEFORE bot init
load_dotenv()
TOKEN = os.getenv("TOKEN")

intents = discord.Intents.all()
bot = commands.Bot(command_prefix="!", intents=intents)

@bot.command()
async def create_server(ctx):
    # Check server count first (limit is 10)
    if len(bot.guilds) >= 10:
        return await ctx.send("Error: Bot is in too many servers to create a new one.")

    try:
        # Create the guild
        guild = await bot.create_guild(name="Discord Republic")

        # Give Discord a moment to register the new guild
        # or use bot.fetch_guild(guild.id) if the object is stale
        channel = await guild.create_text_channel('entrance')
        invite = await channel.create_invite(max_age=0, max_uses=0)

        await ctx.send(f"Server created! Join here: {invite.url}")
    except discord.HTTPException as e:
        await ctx.send(f"Failed to create server: {e}")

bot.run(TOKEN)
