// SoundEvent.h - an audio event: PlayState hands it to the AudioManager.
#pragma once
#include "../core/SoundId.h"

struct SoundEvent {
    SoundId id;
    float volume;
};
