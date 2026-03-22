from src.player import Player
from src.scene_handlers import play_scene


def introduction_arc(player: Player):
    next = play_scene("introduction#1", player)
    play_scene(next, player)


def main():
    player = Player("Geoff")
    introduction_arc(player)


if __name__ == "__main__":
    main()
