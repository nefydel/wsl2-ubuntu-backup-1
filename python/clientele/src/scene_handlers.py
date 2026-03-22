import json

from src.player import Player
from src.text_handler import speak

SCENES_FILEPATH = "texts/scenes.json"
with open(SCENES_FILEPATH, "r") as scenes_file:
    scenes = json.load(scenes_file)


def play_scene(scene_name: str, player: Player | None = None) -> str | None:
    scene = scenes[scene_name]
    _play_dialogue(scene["lines"], player)

    if "choices" in scene:
        return _handle_choices(scene["choices"], player)

    return None


def _play_dialogue(lines: list[dict], player: Player | None) -> None:
    for line in lines:
        text = line["text"]
        speaker = _resolve_speaker(line.get("speaker"), player)
        delay = line.get("delay")
        pause_before = line.get("pause_before")
        pause_after = line.get("pause_after")

        speak(text, speaker, delay, pause_before, pause_after)
    print()


def _resolve_speaker(speaker: str | None, player: Player | None) -> str | None:
    if speaker == "${player_name}":
        if player is None:
            raise RuntimeError(
                "This scene has player dialogue; player object is a required argument."
            )
        return player.name
    return speaker


def _handle_choices(choices: list[dict], player: Player | None) -> str:
    if player is None:
        raise RuntimeError(
            "This scene has choices; player object is a required argument."
        )

    choices_map = {choice["name"]: choice.get("effects") for choice in choices}
    print(
        f"What will you do?\n[{' | '.join(choice_name for choice_name in choices_map)}]"
    )

    while True:
        choice_name = input(">> ").strip().lower()
        print()

        if choice_name in choices_map:
            effects = choices_map[choice_name]
            if effects is None:
                return choice["next"]

            _apply_effects(effects, player)

            return choice["next"]


def _apply_effects(effects: dict[str, dict], player: Player) -> None:
    for effect_name, effect_value in effects.items():
        match effect_name:
            case "reputation":
                for faction_name, reputation_change in effect_value.items():
                    player.reputation.setdefault(faction_name, 0)
                    player.reputation[faction_name] += reputation_change
            case "karmas":
                for karma in effect_value:
                    player.karmas.add(karma)
