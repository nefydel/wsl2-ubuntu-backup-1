from src.games.fishing.rig.equipment import Equipment


class Handle(Equipment):
    def __init__(self, id, grip):
        super().__init__(id)
        self.grip = grip
