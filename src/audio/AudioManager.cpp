#include "AudioManager.h"
#include <string>
#include "../core/AssetPaths.h"
#include "../core/Random.h"
#include "../core/ResourceLoadException.h"

// Helper functions in an unnamed namespace are private to this .cpp file (encapsulation at file scope).
namespace {
const char* soundFile(SoundId id) {
    switch (id) {
        case SoundId::BlasterShot: return "blaster";
        case SoundId::SpreadShot: return "spread";
        case SoundId::MissileLaunch: return "missile";
        case SoundId::LaserShot: return "laser";
        case SoundId::Explosion: return "explosion";
        case SoundId::BossExplosion: return "boss_explosion";
        case SoundId::PlayerHit: return "hit";
        case SoundId::Pickup: return "pickup";
        case SoundId::PowerUp: return "powerup";
        case SoundId::SpecialAbility: return "special";
        case SoundId::UpgradeBuy: return "upgrade";
        case SoundId::MenuMove: return "menu_move";
        case SoundId::MenuSelect: return "menu_select";
        case SoundId::WaveStart: return "wave_start";
        case SoundId::WaveClear: return "wave_clear";
        case SoundId::Victory: return "victory";
        case SoundId::GameOver: return "game_over";
        default: return "";
    }
}
const char* trackFile(AudioManager::Track t) { return t == AudioManager::Track::Menu ? "music/music_menu.wav" : "music/music_game.wav"; }
}  // namespace

// Constructor: initializes the sound-voice pool, resets rate-limit timers, and tries to load each sound effect.
AudioManager::AudioManager() : voices_(kVoices) {
    lastPlayed_.fill(-10.f);
    for (std::size_t i = 0; i < kSoundCount; ++i) {
        std::string name = soundFile(static_cast<SoundId>(i));
        try {
            buffers_.load(name, assetPaths("sounds/" + name + ".wav"));
            ++loaded_;
        } catch (const ResourceLoadException&) {}   // a missing sound is simply not played
    }
}

// Plays one sound effect only when sound is enabled and its file was loaded; the voice pool allows overlapping sounds.
void AudioManager::play(SoundId id, float volume) {
    if (!soundOn_) return;
    std::string name = soundFile(id);
    if (!buffers_.has(name)) return;
    std::size_t idx = static_cast<std::size_t>(id);
    float now = clock_.getElapsedTime().asSeconds();
    if (now - lastPlayed_[idx] < 0.04f) return;   // avoid stacking the same sound every frame
    for (auto& v : voices_) {
        if (v.getStatus() == sf::Sound::Playing) continue;
        v.setBuffer(buffers_.get(name));
        v.setVolume(70.f * volume);
        bool shot = id == SoundId::BlasterShot || id == SoundId::SpreadShot || id == SoundId::Explosion;
        v.setPitch(shot ? randRange(0.93f, 1.07f) : 1.f);   // small variation keeps repeats from sounding robotic
        v.play();
        lastPlayed_[idx] = now;
        return;
    }
}

// Selects and starts looping background music. It avoids restarting the same track unnecessarily.
void AudioManager::playMusic(Track t) {
    wanted_ = t;
    if (!musicOn_ || t == Track::None) { music_.stop(); playing_ = Track::None; return; }
    if (playing_ == t && music_.getStatus() == sf::Music::Playing) return;
    for (const auto& path : assetPaths(trackFile(t))) {
        if (music_.openFromFile(path)) {
            music_.setLoop(true);
            music_.setVolume(35.f);
            music_.play();
            playing_ = t;
            return;
        }
    }
    playing_ = Track::None;   // no music file found: stay silent
}

// Stops the current music and clears the remembered track selection.
void AudioManager::stopMusic() {
    wanted_ = Track::None;
    music_.stop();
    playing_ = Track::None;
}

// Updates the music setting; turning music back on resumes the track that was previously requested.
void AudioManager::setMusicEnabled(bool on) {
    musicOn_ = on;
    if (!on) { music_.stop(); playing_ = Track::None; }
    else playMusic(wanted_);
}
