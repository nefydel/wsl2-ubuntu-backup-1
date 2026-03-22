from sqlite3 import connect, Row
from json import loads, dumps
from os import listdir, path
from discord import Embed, Interaction

# === Directory Helpers === #
def dir_to_dict(path : str) -> dict[str, str | dict] | dict[None]:
    # Recursively converts a directory structure into a nested dictionary
    # where keys are file/folder names and values are file contents or sub-dictionaries
    # Example:
    # {
    #     "folder1": {
    #         "file1.txt": "Content of file1",
    #         "subfolder": {
    #             "file2.txt": "Content of file2"
    #         }
    #     },
    #     "file3.txt": "Content of file3"
    # }
    tree = {}
    for entry in listdir(path):
        full_path = path.join(path, entry)
        if path.isdir(full_path):
            tree[entry] = dir_to_dict(full_path)
        else:
            with open(full_path, "r", encoding="utf-8") as f:
                tree[entry] = f.read()
    return tree

# === Player Data Helpers === #
DB_PATH = "players.db"
def load_player(user_id: int) -> dict | None:
    # Loads player data from the SQLite database for a given user ID
    # Returns a dictionary of player data if found, otherwise None
    # Example return value:
    # {
    #     "user_id": 123456789,
    #     "level": 5,
    #     "experience": 1500,
    #     "stats": {
    #         "hp": 100,
    #         "attack": 20,
    #         "defense": 15,
    #         "speed": 10
    #     },
    #     "inventory": {"potion": 3, "sword": 1},
    #     "dungeons": ["dungeon1", "dungeon2"]
    # }
    conn = connect(DB_PATH)
    conn.row_factory = Row
    c = conn.cursor()
    c.execute("""
        SELECT user_id, level, experience, hp, attack, defense, speed, inventory, dungeons
        FROM players
        WHERE user_id = ?
    """, (str(user_id),))
    row = c.fetchone()
    conn.close()

    if row:
        return {
            "user_id": int(row["user_id"]),
            "level": row["level"],
            "experience": row["experience"],
            "stats": {
                "hp": row["hp"],
                "attack": row["attack"],
                "defense": row["defense"],
                "speed": row["speed"]
            },
            "inventory": loads(row["inventory"]),
            "dungeons": loads(row["dungeons"])
        }

    return None
        
def save_player(player: dict) -> None:
    # Saves player data to the SQLite database
    # Creates the database and table if they don't exist  
    conn = connect(DB_PATH)
    c = conn.cursor()

    c.execute("""
        INSERT OR REPLACE INTO players
        (user_id, level, experience, hp, attack, defense, speed, inventory, dungeons)
        VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)
        """, (
        str(player["user_id"]),
        player.get("level", 1),
        player.get("experience", 0),
        player.get("stats", {}).get("hp", 100),
        player.get("stats", {}).get("attack", 10),
        player.get("stats", {}).get("defense", 5),
        player.get("stats", {}).get("speed", 5),
        dumps(player.get("inventory", {})),
        dumps(player.get("dungeons", []))
    ))

    conn.commit()
    conn.close()

# === Error Checking Helpers === #
async def is_registered(interaction: Interaction) -> bool:
    # Checks if the user associated with the interaction is a registered player
    # If not registered, sends an ephemeral message prompting registration
    # Returns True if registered, False otherwise
    user_id = interaction.user.id
    player = load_player(user_id)

    if not player:
        await interaction.response.send_message(
            embed=Embed(
                title="🚨 **Intruder Alert!**",
                description="You are not a recognized user!\n-# Register with /sudo register",
                color=0xFF0000
            ),
            ephemeral=True
        )
        return False
    return True

# === Database Helpers === #
def add_dungeon(user_id: int, dungeon_hash: str) -> None:
    # Adds a dungeon entry to the SQLite database for a given user ID and dungeon hash
    # Creates the database and table if they don't exist
    # Example:
    # add_dungeon(123456789, "abc123def456")
    # This will insert a new row into the dungeons table with
    # user_id "123456789" and dungeon_hash "abc123def456"
    conn = connect("dungeons.db")
    c = conn.cursor()
    c.execute("INSERT INTO dungeons (user_id, dungeon_hash) VALUES (?, ?)", (str(user_id), dungeon_hash))
    conn.commit()
    conn.close()

def get_dungeons(user_id: int) -> list[str] | list[None]:
    # Retrieves a list of dungeon hashes associated with a given user ID from the SQLite database
    # Example:
    # dungeons = get_dungeons(123456789)
    # This will return a list of dungeon hashes for the user with ID "123456789"
    # Example return value: ["abc123def456", "ghi789jkl012"]
    # If the user has no dungeons, returns an empty list
    conn = connect("dungeons.db")
    c = conn.cursor()
    c.execute("SELECT dungeon_hash FROM dungeons WHERE user_id = ?", (str(user_id),))
    dungeons = [row[0] for row in c.fetchall()]
    conn.close()
    return dungeons