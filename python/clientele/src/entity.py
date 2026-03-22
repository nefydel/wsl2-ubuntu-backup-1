class Entity:
    def __init__(self, species, name=None):
        self.name = name
        self.species = species
        self.inventory = {}  # item : amount
