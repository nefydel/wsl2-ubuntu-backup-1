from src.games.fishing.rig.equipment import Equipment


class Pole(Equipment):
    def __init__(self, id, flex):
        super().__init__(id)
        self.flex = flex
