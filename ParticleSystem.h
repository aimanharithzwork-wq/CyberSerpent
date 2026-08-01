#ifndef PARTICLE_SYSTEM_H
#define PARTICLE_SYSTEM_H

#include <SFML/Graphics.hpp>
#include <vector>

struct Particle {
    sf::Vector2f position;
    sf::Vector2f velocity;
    sf::Color color;
    float lifetime;
    float maxLifetime;
    float size;
    float initialSize;
    float rotation;
    float angularVelocity;
};

class ParticleSystem {
public:
    ParticleSystem();
    ~ParticleSystem() = default;

    void update(float dt);
    void render(sf::RenderTarget& target) const;

    // Burst Emitters
    void emitFoodBurst(sf::Vector2f position, sf::Color color, int count = 35);
    void emitDeathExplosion(sf::Vector2f position, sf::Color color, int count = 120);
    void emitPowerupSparkles(sf::Vector2f position, sf::Color color, int count = 45);
    void emitTrail(sf::Vector2f position, sf::Color color);
    void emitAmbientDust(sf::FloatRect bounds, int count = 2);

    void clear();

private:
    std::vector<Particle> m_particles;
};

#endif // PARTICLE_SYSTEM_H
