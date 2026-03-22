from src.entity import Entity


class Person(Entity):
    def __init__(self, species, name):
        super().__init__(species, name)
        self.karmas = set()
        self.reputation = {}  # faction : amount
