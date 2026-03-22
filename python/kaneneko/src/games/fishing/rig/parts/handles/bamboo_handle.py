from .handle import Handle


class BambooHandle(Handle):
    def __init__(self, id):
        super().__init__(id, 100)
