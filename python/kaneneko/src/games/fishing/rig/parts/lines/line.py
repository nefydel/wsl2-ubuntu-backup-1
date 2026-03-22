from src.games.fishing.rig.equipment import Equipment


class Line(Equipment):
    def __init__(self, id, tensile):
        super().__init__(id)
        self.tensile = tensile
