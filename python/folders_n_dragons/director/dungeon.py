from pathlib import Path
from random import choice
from json import load

class Dungeon:
    class DungeonRoom:
        # Represents a single room in the dungeon
        def __init__(self, path: Path):
            self.path = path
            self.name = path.name
            self.story = self.load_story()
            self.scrolls = list(path.glob("*.txt"))
            self.beasts = list(path.glob("*.beast"))

        def load_story(self):
            # Load the first markdown file as the room's story
            md_files = list(self.path.glob("*.md"))
            return md_files[0] if md_files else None

        def random_beast(self):
            # Return a random beast file from the room
            return choice(self.beasts) if self.beasts else None
    
    def __init__(self, dungeon_id: str, root_path: str):
        # Represents a dungeon with multiple rooms
        self.id = dungeon_id
        self.root = Path(root_path)
        self.name = self.root.name
    
        self.display_name = self.name  
        info_path = self.root / "dungeon.info"
        if info_path.exists():
            with info_path.open("r", encoding="utf-8") as f:
                metadata = load(f)
            self.display_name = metadata.get("dungeon_name", self.name)
            self.uploader = metadata.get("uploader")
        else:
            self.uploader = None

        self.rooms = self.load_rooms()

    def load_rooms(self):
        # Load all rooms from the dungeon directory
        rooms : {Dungeon.DungeonRoom} = {}
        for folder in self.root.iterdir():
            if folder.is_dir():
                rooms[folder.name] = Dungeon.DungeonRoom(folder)
        return rooms