#include "SoundManager.h"
#include <cmath>
#include <random>
#include <iostream>

namespace {
    constexpr unsigned int SAMPLE_RATE = 44100;
    constexpr float PI = 3.14159265358979323846f;
}

SoundManager::SoundManager() 
    : m_muted(false), m_volume(80.0f), m_audioAvailable(true) {
    try {
        generateProceduralAudio();
    } catch (...) {
        std::cerr << "[SoundManager] Audio device unavailable. Audio disabled gracefully." << std::endl;
        m_audioAvailable = false;
    }
}

void SoundManager::generateProceduralAudio() {
    m_buffers[SoundEffect::EatNormal] = generateEatNormalBuffer();
    m_buffers[SoundEffect::EatPowerup] = generateEatPowerupBuffer();
    m_buffers[SoundEffect::Die] = generateDieBuffer();
    m_buffers[SoundEffect::ButtonClick] = generateButtonClickBuffer();
    m_buffers[SoundEffect::ShieldBlock] = generateShieldBlockBuffer();
}

sf::SoundBuffer SoundManager::generateEatNormalBuffer() {
    // Upward pitch sine sweep (440Hz -> 880Hz over 0.08s)
    float duration = 0.08f;
    size_t sampleCount = static_cast<size_t>(SAMPLE_RATE * duration);
    std::vector<sf::Int16> samples(sampleCount);

    float phase = 0.0f;
    for (size_t i = 0; i < sampleCount; ++i) {
        float progress = static_cast<float>(i) / sampleCount;
        float freq = 440.0f + progress * 440.0f; // 440Hz to 880Hz
        float envelope = 1.0f - progress;         // Fade out

        phase += (2.0f * PI * freq) / SAMPLE_RATE;
        float value = std::sin(phase) * envelope * 0.7f;
        samples[i] = static_cast<sf::Int16>(value * 32767.0f);
    }

    sf::SoundBuffer buffer;
    buffer.loadFromSamples(samples.data(), samples.size(), 1, SAMPLE_RATE);
    return buffer;
}

sf::SoundBuffer SoundManager::generateEatPowerupBuffer() {
    // 3-note synth arpeggio (C5: 523.25Hz, E5: 659.25Hz, G5: 783.99Hz)
    float duration = 0.24f;
    size_t sampleCount = static_cast<size_t>(SAMPLE_RATE * duration);
    std::vector<sf::Int16> samples(sampleCount);

    float notes[3] = { 523.25f, 659.25f, 783.99f };
    float phase = 0.0f;

    for (size_t i = 0; i < sampleCount; ++i) {
        float progress = static_cast<float>(i) / sampleCount;
        int noteIdx = std::min(2, static_cast<int>(progress * 3.0f));
        float freq = notes[noteIdx];

        // Square wave with envelope for vintage synth arcade feel
        phase += (2.0f * PI * freq) / SAMPLE_RATE;
        float rawWave = (std::sin(phase) >= 0.0f) ? 1.0f : -1.0f;
        float envelope = std::sin(progress * PI); // Smooth bell curve envelope

        float value = rawWave * envelope * 0.4f;
        samples[i] = static_cast<sf::Int16>(value * 32767.0f);
    }

    sf::SoundBuffer buffer;
    buffer.loadFromSamples(samples.data(), samples.size(), 1, SAMPLE_RATE);
    return buffer;
}

sf::SoundBuffer SoundManager::generateDieBuffer() {
    // Low noise/sawtooth explosion impact (350Hz -> 50Hz pitch drop + noise over 0.5s)
    float duration = 0.50f;
    size_t sampleCount = static_cast<size_t>(SAMPLE_RATE * duration);
    std::vector<sf::Int16> samples(sampleCount);

    std::mt19937 rng(42);
    std::uniform_real_distribution<float> noiseDist(-1.0f, 1.0f);

    float phase = 0.0f;
    for (size_t i = 0; i < sampleCount; ++i) {
        float progress = static_cast<float>(i) / sampleCount;
        float freq = 350.0f * (1.0f - progress) + 50.0f;
        float envelope = std::pow(1.0f - progress, 1.8f);

        phase += (2.0f * PI * freq) / SAMPLE_RATE;
        float sawWave = 2.0f * (phase / (2.0f * PI) - std::floor(phase / (2.0f * PI) + 0.5f));
        float noise = noiseDist(rng);

        float value = (sawWave * 0.6f + noise * 0.4f) * envelope * 0.8f;
        samples[i] = static_cast<sf::Int16>(value * 32767.0f);
    }

    sf::SoundBuffer buffer;
    buffer.loadFromSamples(samples.data(), samples.size(), 1, SAMPLE_RATE);
    return buffer;
}

sf::SoundBuffer SoundManager::generateButtonClickBuffer() {
    // Quick crisp high tick (900Hz decaying over 0.04s)
    float duration = 0.04f;
    size_t sampleCount = static_cast<size_t>(SAMPLE_RATE * duration);
    std::vector<sf::Int16> samples(sampleCount);

    float phase = 0.0f;
    for (size_t i = 0; i < sampleCount; ++i) {
        float progress = static_cast<float>(i) / sampleCount;
        float freq = 900.0f;
        float envelope = (1.0f - progress) * (1.0f - progress);

        phase += (2.0f * PI * freq) / SAMPLE_RATE;
        float value = std::sin(phase) * envelope * 0.5f;
        samples[i] = static_cast<sf::Int16>(value * 32767.0f);
    }

    sf::SoundBuffer buffer;
    buffer.loadFromSamples(samples.data(), samples.size(), 1, SAMPLE_RATE);
    return buffer;
}

sf::SoundBuffer SoundManager::generateShieldBlockBuffer() {
    // Dual frequency resonant sweep (600Hz & 1200Hz over 0.18s)
    float duration = 0.18f;
    size_t sampleCount = static_cast<size_t>(SAMPLE_RATE * duration);
    std::vector<sf::Int16> samples(sampleCount);

    float phase1 = 0.0f;
    float phase2 = 0.0f;
    for (size_t i = 0; i < sampleCount; ++i) {
        float progress = static_cast<float>(i) / sampleCount;
        float freq1 = 600.0f + std::sin(progress * PI) * 300.0f;
        float freq2 = 1200.0f - progress * 400.0f;
        float envelope = std::sin(progress * PI);

        phase1 += (2.0f * PI * freq1) / SAMPLE_RATE;
        phase2 += (2.0f * PI * freq2) / SAMPLE_RATE;

        float value = (std::sin(phase1) + 0.5f * std::sin(phase2)) * envelope * 0.5f;
        samples[i] = static_cast<sf::Int16>(value * 32767.0f);
    }

    sf::SoundBuffer buffer;
    buffer.loadFromSamples(samples.data(), samples.size(), 1, SAMPLE_RATE);
    return buffer;
}

void SoundManager::playSound(SoundEffect effect) {
    if (m_muted || !m_audioAvailable) return;

    auto it = m_buffers.find(effect);
    if (it == m_buffers.end()) return;

    // Clean up finished sound instances
    for (auto soundIt = m_activeSounds.begin(); soundIt != m_activeSounds.end(); ) {
        if ((*soundIt)->getStatus() == sf::Sound::Stopped) {
            soundIt = m_activeSounds.erase(soundIt);
        } else {
            ++soundIt;
        }
    }

    try {
        auto sound = std::make_unique<sf::Sound>();
        sound->setBuffer(it->second);
        sound->setVolume(m_volume);
        sound->play();
        m_activeSounds.push_back(std::move(sound));
    } catch (...) {
        // Handle playback hardware exceptions gracefully
    }
}

void SoundManager::setMuted(bool muted) {
    m_muted = muted;
}

bool SoundManager::isMuted() const {
    return m_muted;
}

void SoundManager::setMasterVolume(float volume) {
    m_volume = std::max(0.0f, std::min(100.0f, volume));
}

float SoundManager::getMasterVolume() const {
    return m_volume;
}
