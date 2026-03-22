from src import text_handler
from src.person import Person
from src.species_enum import Species


class Player(Person):
    def __init__(self, name: str):
        super().__init__(Species.HUMAN, name)

    def speak(self, text: str) -> None:
        text_handler.speak(self.name, text)
