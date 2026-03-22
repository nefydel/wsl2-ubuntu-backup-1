from .fish import Fish
from .rig.equipment import Equipment
from .rig.rig import Rig


class Fisher:
    def __init__(self, id: int):
        self._id: int = id
        self._gold: int = 0
        self._rig: Rig = Rig.get_starter_rig()
        self._bag: dict[type[Equipment], int] = { }
        self._bucket: list[Fish] = [ ]

    @property
    def gold(self):
        return self._gold

    @gold.setter
    def gold(self, value):
        self._gold = value

    @property
    def id(self):
        return self._id

    @property
    def rig(self):
        return self._rig

    @property
    def bag(self):
        return self._bag

    @property
    def bucket(self):
        return self._bucket

