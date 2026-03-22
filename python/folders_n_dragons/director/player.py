from discord import User, Member
import game_state

class Player:
    def __init__(self, user: User | Member):
        self.user_id = user.id
        self.level = 1
        self.experience = 0
        self.stats = {
            "hp": 100,
            "attack": 10,
            "defense": 5,
            "speed": 5,
        }
        self.inventory = {}
        self.dungeons = []

    def join_dungeon(self, dungeon_id: str) -> None:
        self.joined_dungeon = dungeon_id

    def leave_dungeon(self) -> None:
        self.joined_dungeon = None

    def current_dungeon(self) -> game_state.Dungeon | None:
        if not hasattr(self, 'joined_dungeon') or self.joined_dungeon is None:
            return None
        return game_state.dungeons.get(self.joined_dungeon)

    @property
    def hp(self):
        return self.stats["hp"]

    @hp.setter
    def hp(self, value):
        self.stats["hp"] = value

    @property
    def attack(self):
        return self.stats["attack"]

    @attack.setter
    def attack(self, value):
        self.stats["attack"] = value

    @property
    def defense(self):
        return self.stats["defense"]

    @defense.setter
    def defense(self, value):
        self.stats["defense"] = value

    @property
    def speed(self):
        return self.stats["speed"]

    @speed.setter
    def speed(self, value):
        self.stats["speed"] = value

    def to_dict(self):
        return {
            "user_id": self.user_id,
            "level": self.level,
            "experience": self.experience,
            "inventory": self.inventory,
            "stats": self.stats,
        }

    @classmethod
    def from_dict(cls, data):
        obj = cls.__new__(cls)
        obj.user_id = data["user_id"]
        obj.level = data.get("level", 1)
        obj.experience = data.get("experience", 0)
        obj.inventory = data.get("inventory", {})
        obj.stats = data.get("stats", {"hp": 100, "attack": 10, "defense": 5, "speed": 5})
        return obj
