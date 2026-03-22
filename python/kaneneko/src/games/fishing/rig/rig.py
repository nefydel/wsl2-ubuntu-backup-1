from __future__ import annotations

from . import parts


class Rig:
    def __init__(self, handle, reel, pole, line, hook):
        self.handle = handle
        self.reel = reel
        self.pole = pole
        self.line = line
        self.hook = hook

    @staticmethod
    def get_starter_rig() -> Rig:
        return Rig(parts.BambooHandle,
                   parts.PinReel,
                   parts.BambooPole,
                   parts.NylonLine,
                   parts.CopperHook)
