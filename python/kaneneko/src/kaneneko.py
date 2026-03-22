from os import getenv

import aiosqlite
import interactions
from dotenv import load_dotenv

# Development Variables
_DEVELOPMENT_GUILD = 1021633562463715379

class KanenekoUtils:
    @staticmethod
    async def setup_database(db_name = "kaneneko.db"):
        db = await aiosqlite.connect(db_name)

        await db.execute("PRAGMA foreign_keys = ON")
        await db.execute("""
            CREATE TABLE IF NOT EXISTS players (
                id INTEGER PRIMARY KEY,
                gold INTEGER DEFAULT 0
            )
        """)
        await db.execute("""
            CREATE TABLE IF NOT EXISTS rigs (
                player_id INTEGER PRIMARY KEY,
                handle TEXT,
                reel TEXT,
                pole TEXT,
                line TEXT,
                hook TEXT,
                FOREIGN KEY (player_id) REFERENCES players(id) ON DELETE CASCADE
            )
        """)
        await db.execute("""
            CREATE TABLE IF NOT EXISTS bags (
                player_id INTEGER NOT NULL,
                equipment TEXT NOT NULL,
                count INTEGER NOT NULL DEFAULT 0,
                PRIMARY KEY (player_id, equipment),
                FOREIGN KEY (player_id) REFERENCES players(id) ON DELETE CASCADE
            )
        """)
        await db.execute("""
            CREATE TABLE IF NOT EXISTS bucket (
                player_id INTEGER NOT NULL,
                fish TEXT NOT NULL,
                weight REAL NOT NULL,
                count INTEGER NOT NULL DEFAULT 0,
                PRIMARY KEY (player_id, fish, weight),
                FOREIGN KEY (player_id) REFERENCES players(id) ON DELETE CASCADE
            )
        """)
        await db.commit()

        return db

class Kaneneko(interactions.Client):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs)
        self.db = None

    @interactions.listen()
    async def on_startup(self):
        try:
            self.db = await KanenekoUtils.setup_database()
            print("<Server> our database is all good.")
        except Exception:
            print("<Server> i did an oopsie on the database... It said '{e}'")

    @interactions.listen()
    async def on_ready(self):
        print(f"<{self.user}> I'm ready to feast!")

    @interactions.slash_command("register", description="join the 金猫 cult")
    async def register(self, ctx: interactions.SlashContext):
        ...

def run() -> None:
    print("<Server> setting up the cat. Please wait...")
    load_dotenv()
    bot: interactions.Client = Kaneneko(debug_scope=_DEVELOPMENT_GUILD)
    bot.start(getenv("KANENEKO_TOKEN"))
