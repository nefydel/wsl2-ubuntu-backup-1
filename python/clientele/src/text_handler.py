import sys
import time

from src.text_constants import (
    ALL_TEXT_DELAY_DEFAULT,
    DELAY_DEFAULT,
    PAUSE_AFTER_DEFAULT,
    PAUSE_BEFORE_DEFAULT,
)


def typewrite(text: str, delay: int, end: str = "\n") -> None:
    for char in text:
        sys.stdout.write(char)
        sys.stdout.flush()
        time.sleep(delay)
    print(end=end)


def speak(
    text: str,
    speaker: str = None,
    delay: int = DELAY_DEFAULT,
    pause_before: int = PAUSE_BEFORE_DEFAULT,
    pause_after: int = PAUSE_AFTER_DEFAULT,
    end: str = "\n",
    all_text_delay: int = ALL_TEXT_DELAY_DEFAULT
) -> None:
    time.sleep((pause_before if pause_before is not None else PAUSE_BEFORE_DEFAULT) * all_text_delay)
    
    if speaker:
        print(f"<{speaker}>", end=" ")

    typewrite(text, (delay if delay is not None else DELAY_DEFAULT) * all_text_delay, end)
    time.sleep((pause_after if pause_after is not None else PAUSE_AFTER_DEFAULT) * all_text_delay)
