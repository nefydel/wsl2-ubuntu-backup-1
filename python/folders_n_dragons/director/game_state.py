from pathlib import Path
from dungeon import Dungeon

dungeons = {}
players = {}

def load_dungeons_from_disk(root: str = "dungeons"):
    rootp = Path(root)
    if not rootp.exists():
        return
    for p in rootp.iterdir():
        if p.is_dir():
            dungeons[p.name] = Dungeon(p.name, p)

def load_dungeon_from_disk(dungeon_id: str, root: str = "dungeons"):
    folder = Path(root) / dungeon_id
    if not folder.exists() or not folder.is_dir():
        return None
    try:
        dungeon = Dungeon(dungeon_id, folder)
        dungeons[dungeon_id] = dungeon
        return dungeon
    except Exception:
        return None