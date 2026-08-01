#include "ParticleSystem.h"
#include <cmath>
#include <random>

namespace {
    static std::mt19937 s_rng(1337);

    float randomFloat(float min, float max) {
        std::uniform_real_distribution<float> dist(min, max);
        return dist(s_rng);
    }
}

ParticleSystem::ParticleSystem() {
    m_particles.reserve(1000);
}

void ParticleSystem::update(float dt) {
    for (auto it = m_particles.begin(); it != m_particles.end(); ) {
        it->lifetime -= dt;
        if (it->lifetime <= 0.0f) {
            it = m_particles.erase(it);
        } else {
            // Apply physics: velocity damping and position integration
            it->velocity *= (1.0f - 1.5f * dt); // Subtle drag
            it->position += it->velocity * dt;
            it->rotation += it->angularVelocity * dt;

            // Fade size slightly over lifetime
            float lifeRatio = it->lifetime / it->maxLifetime;
            it->size = it->initialSize * (0.3f + 0.7f * lifeRatio);

            ++it;
        }
    }
}

void ParticleSystem::render(sf::RenderTarget& target) const {
    if (m_particles.empty()) return;

    // Use Additive Blending for neon glow particle accumulation
    sf::RenderStates states;
    states.blendMode = sf::BlendAdd;

    sf::CircleShape particleShape;
    particleShape.setOrigin(0.5f, 0.5f); // Normalized origin

    for (const auto& p : m_particles) {
        float lifeRatio = std::max(0.0f, std::min(1.0f, p.lifetime / p.maxLifetime));
        
        // Calculate faded color based on lifetime ratio
        sf::Color fadedColor = p.color;
        fadedColor.a = static_cast<sf::Uint8>(p.color.a * (lifeRatio * lifeRatio)); // Quadratic fade

        particleShape.setRadius(p.size);
        particleShape.setOrigin(p.size, p.size);
        particleShape.setPosition(p.position);
        particleShape.setFillColor(fadedColor);
        particleShape.setRotation(p.rotation);

        target.draw(particleShape, states);
    }
}

void ParticleSystem::emitFoodBurst(sf::Vector2f position, sf::Color color, int count) {
    for (int i = 0; i < count; ++i) {
        float angle = randomFloat(0.0f, 2.0f * 3.14159265f);
        float speed = randomFloat(80.0f, 320.0f);

        Particle p;
        p.position = position;
        p.velocity = sf::Vector2f(std::cos(angle) * speed, std::sin(angle) * speed);
        p.color = color;
        p.lifetime = randomFloat(0.4f, 0.9f);
        p.maxLifetime = p.lifetime;
        p.initialSize = randomFloat(3.0f, 7.0f);
        p.size = p.initialSize;
        p.rotation = randomFloat(0.0f, 360.0f);
        p.angularVelocity = randomFloat(-180.0f, 180.0f);

        m_particles.push_back(p);
    }
}

void ParticleSystem::emitDeathExplosion(sf::Vector2f position, sf::Color color, int count) {
    for (int i = 0; i < count; ++i) {
        float angle = randomFloat(0.0f, 2.0f * 3.14159265f);
        float speed = randomFloat(120.0f, 650.0f);

        Particle p;
        p.position = position;
        p.velocity = sf::Vector2f(std::cos(angle) * speed, std::sin(angle) * speed);
        
        // Mix explosion color between cyan, magenta, and yellow for intense cyber explosion
        int colorChoice = std::rand() % 3;
        if (colorChoice == 0) p.color = sf::Color(0, 255, 255, 255);       // Cyan
        else if (colorChoice == 1) p.color = sf::Color(255, 0, 180, 255);  // Magenta
        else p.color = sf::Color(255, 230, 0, 255);                        // Electric Gold

        p.lifetime = randomFloat(0.6f, 1.8f);
        p.maxLifetime = p.lifetime;
        p.initialSize = randomFloat(4.0f, 12.0f);
        p.size = p.initialSize;
        p.rotation = randomFloat(0.0f, 360.0f);
        p.angularVelocity = randomFloat(-360.0f, 360.0f);

        m_particles.push_back(p);
    }
}

void ParticleSystem::emitPowerupSparkles(sf::Vector2f position, sf::Color color, int count) {
    for (int i = 0; i < count; ++i) {
        float angle = randomFloat(0.0f, 2.0f * 3.14159265f);
        float speed = randomFloat(50.0f, 220.0f);

        Particle p;
        p.position = position;
        p.velocity = sf::Vector2f(std::cos(angle) * speed, std::sin(angle) * speed);
        p.color = color;
        p.lifetime = randomFloat(0.5f, 1.1f);
        p.maxLifetime = p.lifetime;
        p.initialSize = randomFloat(2.0f, 6.0f);
        p.size = p.initialSize;
        p.rotation = randomFloat(0.0f, 360.0f);
        p.angularVelocity = randomFloat(-90.0f, 90.0f);

        m_particles.push_back(p);
    }
}

void ParticleSystem::emitTrail(sf::Vector2f position, sf::Color color) {
    Particle p;
    p.position = position + sf::Vector2f(randomFloat(-4.0f, 4.0f), randomFloat(-4.0f, 4.0f));
    p.velocity = sf::Vector2f(randomFloat(-15.0f, 15.0f), randomFloat(-15.0f, 15.0f));
    p.color = color;
    p.lifetime = randomFloat(0.2f, 0.4f);
    p.maxLifetime = p.lifetime;
    p.initialSize = randomFloat(3.0f, 6.0f);
    p.size = p.initialSize;
    p.rotation = randomFloat(0.0f, 360.0f);
    p.angularVelocity = randomFloat(-45.0f, 45.0f);

    m_particles.push_back(p);
}

void ParticleSystem::emitAmbientDust(sf::FloatRect bounds, int count) {
    for (int i = 0; i < count; ++i) {
        Particle p;
        p.position = sf::Vector2f(randomFloat(bounds.left, bounds.left + bounds.width),
                                  randomFloat(bounds.top, bounds.top + bounds.height));
        p.velocity = sf::Vector2f(randomFloat(-10.0f, 10.0f), randomFloat(15.0f, 40.0f)); // Slow downward drift
        p.color = sf::Color(0, 200, 255, static_cast<sf::Uint8>(randomFloat(40.0f, 110.0f)));
        p.lifetime = randomFloat(3.0f, 6.0f);
        p.maxLifetime = p.lifetime;
        p.initialSize = randomFloat(1.5f, 3.5f);
        p.size = p.initialSize;
        p.rotation = 0.0f;
        p.angularVelocity = 0.0f;

        m_particles.push_back(p);
    }
}

void ParticleSystem::clear() {
    m_particles.clear();
}
