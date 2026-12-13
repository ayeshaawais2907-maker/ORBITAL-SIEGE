// SoundId.h - every sound effect the game can request. The logic layer only names sounds;
// the AudioManager decides how to play them.
#pragma once

enum class SoundId {
    BlasterShot, SpreadShot, MissileLaunch, LaserShot,
    Explosion, BossExplosion, PlayerHit, Pickup, PowerUp, SpecialAbility, UpgradeBuy,
    MenuMove, MenuSelect, WaveStart, WaveClear, Victory, GameOver,
    Count
};
