from sqlite3 import connect
from discord.ext import commands

class Startup(commands.Cog):
    # This cog handles the bot's startup procedures, including database setup and command syncing.
    # On bot ready, it sets up the database and syncs slash commands.

    def __init__(self, bot: commands.Bot):
        self.bot = bot

    @commands.Cog.listener()
    async def on_ready(self):
        print(f"🐉 {self.bot.user} is ready to oversee the file systems...")

        try:
            synced = await self.bot.tree.sync()
            print(f"🔄 Synced {len(synced)} slash command(s).")
        except Exception as e:
            print(f"❌ Error syncing commands: {e}")

        try:
            conn = connect("players.db")
            c = conn.cursor()
            c.execute('''
                CREATE TABLE IF NOT EXISTS players (
                    user_id TEXT PRIMARY KEY,
                    level INTEGER DEFAULT 1,
                    experience INTEGER DEFAULT 0,
                    hp INTEGER DEFAULT 100,
                    attack INTEGER DEFAULT 10,
                    defense INTEGER DEFAULT 5,
                    speed INTEGER DEFAULT 5,
                    inventory TEXT DEFAULT '{}',
                    dungeons TEXT DEFAULT '[]'
                )
            ''')
            conn.commit()
            conn.close()
            print("🗄️ Database setup complete.")
        except Exception as e:
            print(f"❌ Error setting up database: {e}")

async def setup(bot: commands.Bot):
    await bot.add_cog(Startup(bot))
