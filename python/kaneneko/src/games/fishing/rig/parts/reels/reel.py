from src.games.fishing.rig.equipment import Equipment


class Reel(Equipment):
    def __init__(self, id, torque):
        super().__init__(id)
        self.torque = torque
