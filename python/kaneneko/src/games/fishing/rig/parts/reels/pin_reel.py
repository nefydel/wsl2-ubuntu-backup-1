from .reel import Reel


class PinReel(Reel):
    def __init__(self):
        super().__init__("pin_reel", torque=100)
