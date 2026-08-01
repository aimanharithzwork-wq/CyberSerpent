#include "Food.h"
#include <cmath>
#include <random>
#include <algorithm>

namespace {
    static std::mt19937 s_foodRng(4242);
}

Food::Food()
    : m_gridPosition(10, 10),
      m_worldPosition(420.0f, 420.0f),
      m_type(FoodType::Normal),
      m_pulseTimer(0.0f),
      m_durationTimer(0.0f),
      m_maxDuration(10.0f),
      m_active(true),
      m_cellSize(40.0f) {
}

void Food::spawn(sf::Vector2i gridBounds, const std::vector<sf::Vector2i>& occupiedCells, FoodType typeOverride) {
    std::uniform_int_distribution<int> distX(1, gridBounds.x - 2);
    std::uniform_int_distribution<int> distY(2, gridBounds.y - 2); // Leave space for HUD at top

    sf::Vector2i candidatePos;
    bool valid = false;
    int attempts = 0;

    while (!valid && attempts < 200) {
        candidatePos = sf::Vector2i(distX(s_foodRng), distY(s_foodRng));
        auto it = std::find(occupiedCells.begin(), occupiedCells.end(), candidatePos);
        if (it == occupiedCells.end()) {
            valid = true;
        }
        attempts++;
    }

    m_gridPosition = candidatePos;
    m_worldPosition = sf::Vector2f(
        m_gridPosition.x * m_cellSize + m_cellSize * 0.5f,
        m_gridPosition.y * m_cellSize + m_cellSize * 0.5f
    );

    m_type = typeOverride;
    m_pulseTimer = 0.0f;
    m_active = true;

    if (m_type != FoodType::Normal) {
        m_maxDuration = 8.0f; // 8 seconds duration for rare powerups
        m_durationTimer = m_maxDuration;
    } else {
        m_maxDuration = 0.0f;
        m_durationTimer = 0.0f;
    }
}

void Food::update(float dt) {
    m_pulseTimer += dt;

    if (m_type != FoodType::Normal && m_active) {
        m_durationTimer -= dt;
        if (m_durationTimer <= 0.0f) {
            m_active = false;
        }
    }
}

void Food::render(sf::RenderTarget& target) const {
    if (!m_active) return;

    sf::Color baseColor = getColor();
    float baseRadius = m_cellSize * 0.38f;
    
    // Pulsing animation scale factor
    float pulseScale = 1.0f + 0.12f * std::sin(m_pulseTimer * 6.0f);
    float currentRadius = baseRadius * pulseScale;

    // Render outer translucent glowing halo using Additive Blending
    sf::RenderStates glowStates;
    glowStates.blendMode = sf::BlendAdd;

    sf::CircleShape glowHalo(currentRadius * 1.8f);
    glowHalo.setOrigin(currentRadius * 1.8f, currentRadius * 1.8f);
    glowHalo.setPosition(m_worldPosition);
    sf::Color haloColor = baseColor;
    haloColor.a = 70;
    glowHalo.setFillColor(haloColor);
    target.draw(glowHalo, glowStates);

    // Render bright inner core
    sf::CircleShape coreShape(currentRadius);
    coreShape.setOrigin(currentRadius, currentRadius);
    coreShape.setPosition(m_worldPosition);
    coreShape.setFillColor(baseColor);
    coreShape.setOutlineThickness(2.0f);
    coreShape.setOutlineColor(sf::Color(255, 255, 255, 220));
    target.draw(coreShape);

    // Render center bright highlight dot
    sf::CircleShape centerHighlight(currentRadius * 0.35f);
    centerHighlight.setOrigin(currentRadius * 0.35f, currentRadius * 0.35f);
    centerHighlight.setPosition(m_worldPosition - sf::Vector2f(currentRadius * 0.25f, currentRadius * 0.25f));
    centerHighlight.setFillColor(sf::Color(255, 255, 255, 240));
    target.draw(centerHighlight);

    // Render decaying timer arc/ring for special powerups
    if (m_type != FoodType::Normal && m_maxDuration > 0.0f) {
        float ratio = std::max(0.0f, m_durationTimer / m_maxDuration);
        float ringRadius = currentRadius * 1.5f;

        sf::CircleShape timerRing(ringRadius);
        timerRing.setOrigin(ringRadius, ringRadius);
        timerRing.setPosition(m_worldPosition);
        timerRing.setFillColor(sf::Color::Transparent);
        
        sf::Color ringColor = baseColor;
        ringColor.a = static_cast<sf::Uint8>(120 + 135 * (1.0f - ratio)); // Flashes faster when expiring
        timerRing.setOutlineColor(ringColor);
        timerRing.setOutlineThickness(2.5f);
        target.draw(timerRing);
    }
}

sf::Vector2i Food::getGridPosition() const {
    return m_gridPosition;
}

sf::Vector2f Food::getWorldPosition() const {
    return m_worldPosition;
}

FoodType Food::getType() const {
    return m_type;
}

int Food::getPoints() const {
    switch (m_type) {
        case FoodType::Normal: return 10;
        case FoodType::SpeedBoost: return 15;
        case FoodType::DoublePoints: return 20;
        case FoodType::Shrink: return 25;
        case FoodType::Shield: return 30;
    }
    return 10;
}

bool Food::isExpired() const {
    return !m_active;
}

bool Food::isActive() const {
    return m_active;
}

sf::Color Food::getColor() const {
    switch (m_type) {
        case FoodType::Normal:       return sf::Color(255, 0, 180);   // Neon Magenta
        case FoodType::SpeedBoost:   return sf::Color(255, 230, 0);   // Electric Gold
        case FoodType::DoublePoints: return sf::Color(170, 0, 255);   // Radiant Violet
        case FoodType::Shrink:       return sf::Color(0, 255, 120);   // Emerald Cyber
        case FoodType::Shield:       return sf::Color(0, 220, 255);   // Aqua Cyan
    }
    return sf::Color(255, 0, 180);
}
