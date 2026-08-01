#ifndef SOUND_MANAGER_H
#define SOUND_MANAGER_H

#include <SFML/Audio.hpp>
#include <unordered_map>
#include <memory>
#include <vector>

enum class SoundEffect {
    EatNormal,
    EatPowerup,
    Die,
    ButtonClick,
    ShieldBlock
};

class SoundManager {
public:
    SoundManager();
    ~SoundManager() = default;

    void playSound(SoundEffect effect);
    void setMuted(bool muted);
    bool isMuted() const;
    void setMasterVolume(float volume);
    float getMasterVolume() const;

private:
    void generateProceduralAudio();
    sf::SoundBuffer generateEatNormalBuffer();
    sf::SoundBuffer generateEatPowerupBuffer();
    sf::SoundBuffer generateDieBuffer();
    sf::SoundBuffer generateButtonClickBuffer();
    sf::SoundBuffer generateShieldBlockBuffer();

    std::unordered_map<SoundEffect, sf::SoundBuffer> m_buffers;
    std::vector<std::unique_ptr<sf::Sound>> m_activeSounds;
    bool m_muted;
    float m_volume;
    bool m_audioAvailable;
};

#endif // SOUND_MANAGER_H
