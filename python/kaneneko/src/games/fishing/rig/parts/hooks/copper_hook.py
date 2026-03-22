from .hook import Hook


class CopperHook(Hook):
    def __init__(self):
        super().__init__("copper_hook", 100)
