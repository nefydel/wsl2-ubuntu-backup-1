from src.games.fishing.rig.equipment import Equipment


class Hook(Equipment):
    def __init__(self, id, pierce):
        super().__init__(id)
        self.pierce = pierce
