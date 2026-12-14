// AudioManager.h - plays sound effects and music. Audio is optional: if files or the audio
// device are missing the game simply runs silently.
#pragma once
#include <SFML/Audio.hpp>
#include <array>
#include <vector>
#include "../core/ResourceManager.h"
#include "../core/SoundId.h"

// AudioManager groups sound and music behavior behind one public interface (encapsulation).
class AudioManager {
public:
// Scoped enum: track names are grouped under AudioManager and cannot be confused with unrelated enum values.
    enum class Track { None, Menu, Game };

    AudioManager();   // loads every file it can find; never throws

    void play(SoundId id, float volume = 1.f);
    void playMusic(Track t);   // does nothing if that track is already playing
    void stopMusic();
    void setSoundEnabled(bool on) { soundOn_ = on; }
    void setMusicEnabled(bool on);
    int loadedCount() const { return loaded_; }

private:
    static constexpr std::size_t kVoices = 16;
    static constexpr std::size_t kSoundCount = static_cast<std::size_t>(SoundId::Count);

// Template use: ResourceManager manages SFML sound buffers; AudioManager owns this resource manager (composition).
    ResourceManager<sf::SoundBuffer> buffers_;
// A vector stores multiple simultaneous sound players; AudioManager owns this pool (composition).
    std::vector<sf::Sound> voices_;              // fixed pool of simultaneous sounds
    std::array<float, kSoundCount> lastPlayed_;  // per-sound rate limit
    sf::Clock clock_;
    sf::Music music_;
    Track wanted_{Track::None}, playing_{Track::None};
    bool soundOn_{true}, musicOn_{true};
    int loaded_{0};
};
