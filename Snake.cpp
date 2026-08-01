#include "Snake.h"
#include <cmath>
#include <algorithm>

namespace {
    sf::Vector2f lerp(const sf::Vector2f& a, const sf::Vector2f& b, float t) {
        return a + (b - a) * t;
    }
}

Snake::Snake()
    : m_currentDir(1, 0),
      m_nextDir(1, 0),
      m_moveTimer(0.0f),
      m_baseMoveInterval(0.11f),
      m_moveInterval(0.11f),
      m_interpolationFactor(0.0f),
      m_cellSize(40.0f),
      m_pendingGrowth(0),
      m_alive(true),
      m_speedBoostTimer(0.0f),
      m_doublePointsTimer(0.0f),
      m_shieldTimer(0.0f),
      m_shieldActive(false) {
    reset(sf::Vector2i(8, 8));
}

void Snake::reset(sf::Vector2i startPos, int initialLength) {
    m_bodyGrid.clear();
    m_prevBodyGrid.clear();

    m_currentDir = sf::Vector2i(1, 0);
    m_nextDir = sf::Vector2i(1, 0);

    for (int i = 0; i < initialLength; ++i) {
        sf::Vector2i segment(startPos.x - i, startPos.y);
        m_bodyGrid.push_back(segment);
        m_prevBodyGrid.push_back(segment);
    }

    m_moveTimer = 0.0f;
    m_moveInterval = m_baseMoveInterval;
    m_interpolationFactor = 0.0f;
    m_pendingGrowth = 0;
    m_alive = true;

    m_speedBoostTimer = 0.0f;
    m_doublePointsTimer = 0.0f;
    m_shieldTimer = 0.0f;
    m_shieldActive = false;

    m_cachedOccupiedCells.assign(m_bodyGrid.begin(), m_bodyGrid.end());
}

void Snake::handleInput(sf::Keyboard::Key key) {
    if (key == sf::Keyboard::W || key == sf::Keyboard::Up) {
        if (m_currentDir.y == 0) m_nextDir = sf::Vector2i(0, -1);
    } else if (key == sf::Keyboard::S || key == sf::Keyboard::Down) {
        if (m_currentDir.y == 0) m_nextDir = sf::Vector2i(0, 1);
    } else if (key == sf::Keyboard::A || key == sf::Keyboard::Left) {
        if (m_currentDir.x == 0) m_nextDir = sf::Vector2i(-1, 0);
    } else if (key == sf::Keyboard::D || key == sf::Keyboard::Right) {
        if (m_currentDir.x == 0) m_nextDir = sf::Vector2i(1, 0);
    }
}

void Snake::update(float dt, sf::Vector2i gridBounds) {
    if (!m_alive) return;

    // Update active powerup timers
    if (m_speedBoostTimer > 0.0f) {
        m_speedBoostTimer -= dt;
        m_moveInterval = m_baseMoveInterval * 0.60f; // 40% speed boost
    } else {
        m_moveInterval = m_baseMoveInterval;
    }

    if (m_doublePointsTimer > 0.0f) {
        m_doublePointsTimer -= dt;
    }

    if (m_shieldTimer > 0.0f) {
        m_shieldTimer -= dt;
        if (m_shieldTimer <= 0.0f) {
            m_shieldActive = false;
        }
    }

    // Advance frame movement interpolation
    m_moveTimer += dt;
    m_interpolationFactor = std::min(1.0f, m_moveTimer / m_moveInterval);

    // Discrete grid step step update when move timer completes interval
    if (m_moveTimer >= m_moveInterval) {
        m_moveTimer -= m_moveInterval;
        m_currentDir = m_nextDir;

        // Store previous state for interpolation rendering
        m_prevBodyGrid = m_bodyGrid;

        // Calculate new head position
        sf::Vector2i newHead = m_bodyGrid.front() + m_currentDir;

        // Push new head
        m_bodyGrid.push_front(newHead);

        // Handle growth or tail truncation
        if (m_pendingGrowth > 0) {
            m_pendingGrowth--;
            // Prev body size adjustment for newly grown segment
            m_prevBodyGrid.push_back(m_prevBodyGrid.back());
        } else {
            m_bodyGrid.pop_back();
        }

        m_cachedOccupiedCells.assign(m_bodyGrid.begin(), m_bodyGrid.end());
    }
}

void Snake::render(sf::RenderTarget& target) const {
    if (m_bodyGrid.empty()) return;

    size_t segmentCount = m_bodyGrid.size();
    float t = std::min(1.0f, std::max(0.0f, m_interpolationFactor));

    // Render outer radiant glow pass using Additive Blend Mode
    sf::RenderStates glowStates;
    glowStates.blendMode = sf::BlendAdd;

    for (size_t i = 0; i < segmentCount; ++i) {
        sf::Vector2i curCell = m_bodyGrid[i];
        sf::Vector2i prevCell = (i < m_prevBodyGrid.size()) ? m_prevBodyGrid[i] : curCell;

        sf::Vector2f startWorld(prevCell.x * m_cellSize + m_cellSize * 0.5f, prevCell.y * m_cellSize + m_cellSize * 0.5f);
        sf::Vector2f endWorld(curCell.x * m_cellSize + m_cellSize * 0.5f, curCell.y * m_cellSize + m_cellSize * 0.5f);
        sf::Vector2f pos = lerp(startWorld, endWorld, t);

        float ratio = static_cast<float>(i) / std::max(1.0f, static_cast<float>(segmentCount - 1));
        float segmentRadius = (m_cellSize * 0.42f) * (1.0f - ratio * 0.35f);

        // Render outer cyan/blue glow halo
        sf::CircleShape glowHalo(segmentRadius * 1.6f);
        glowHalo.setOrigin(segmentRadius * 1.6f, segmentRadius * 1.6f);
        glowHalo.setPosition(pos);

        sf::Color auraColor = (i == 0) ? sf::Color(0, 255, 255, 110) : sf::Color(0, 150, 255, static_cast<sf::Uint8>(90 * (1.0f - ratio)));
        if (m_shieldActive) {
            auraColor = sf::Color(0, 220, 255, 140); // Aqua shield glow
        }
        glowHalo.setFillColor(auraColor);
        target.draw(glowHalo, glowStates);
    }

    // Render solid neon core segments pass
    for (size_t i = 0; i < segmentCount; ++i) {
        sf::Vector2i curCell = m_bodyGrid[i];
        sf::Vector2i prevCell = (i < m_prevBodyGrid.size()) ? m_prevBodyGrid[i] : curCell;

        sf::Vector2f startWorld(prevCell.x * m_cellSize + m_cellSize * 0.5f, prevCell.y * m_cellSize + m_cellSize * 0.5f);
        sf::Vector2f endWorld(curCell.x * m_cellSize + m_cellSize * 0.5f, curCell.y * m_cellSize + m_cellSize * 0.5f);
        sf::Vector2f pos = lerp(startWorld, endWorld, t);

        float ratio = static_cast<float>(i) / std::max(1.0f, static_cast<float>(segmentCount - 1));
        float segmentRadius = (m_cellSize * 0.42f) * (1.0f - ratio * 0.35f);

        sf::CircleShape segmentShape(segmentRadius);
        segmentShape.setOrigin(segmentRadius, segmentRadius);
        segmentShape.setPosition(pos);

        if (i == 0) {
            // Head segment styling
            sf::Color headColor = sf::Color(0, 255, 255); // Vibrant Cyan Head
            segmentShape.setFillColor(headColor);
            segmentShape.setOutlineThickness(2.5f);
            segmentShape.setOutlineColor(sf::Color(255, 255, 255, 240));
            target.draw(segmentShape);

            // Render Head Eyes indicating movement direction
            sf::Vector2f eyeOffsetDir(static_cast<float>(m_currentDir.x), static_cast<float>(m_currentDir.y));
            sf::Vector2f perpDir(-eyeOffsetDir.y, eyeOffsetDir.x);

            float eyeSpacing = segmentRadius * 0.45f;
            float eyeForward = segmentRadius * 0.35f;

            sf::Vector2f eye1Pos = pos + eyeOffsetDir * eyeForward + perpDir * eyeSpacing;
            sf::Vector2f eye2Pos = pos + eyeOffsetDir * eyeForward - perpDir * eyeSpacing;

            sf::CircleShape eye(segmentRadius * 0.22f);
            eye.setOrigin(segmentRadius * 0.22f, segmentRadius * 0.22f);
            eye.setFillColor(sf::Color(255, 255, 255));

            eye.setPosition(eye1Pos);
            target.draw(eye);

            eye.setPosition(eye2Pos);
            target.draw(eye);

        } else {
            // Body segments gradient from Bright Cyan to Deep Electric Blue
            sf::Uint8 r = static_cast<sf::Uint8>(0);
            sf::Uint8 g = static_cast<sf::Uint8>(255 - ratio * 150);
            sf::Uint8 b = static_cast<sf::Uint8>(240 + ratio * 15);

            segmentShape.setFillColor(sf::Color(r, g, b));
            target.draw(segmentShape);
        }
    }

    // Render Shield Aura Bubble if active
    if (m_shieldActive) {
        sf::Vector2i curHeadCell = m_bodyGrid.front();
        sf::Vector2i prevHeadCell = m_prevBodyGrid.front();

        sf::Vector2f startHeadWorld(prevHeadCell.x * m_cellSize + m_cellSize * 0.5f, prevHeadCell.y * m_cellSize + m_cellSize * 0.5f);
        sf::Vector2f endHeadWorld(curHeadCell.x * m_cellSize + m_cellSize * 0.5f, curHeadCell.y * m_cellSize + m_cellSize * 0.5f);
        sf::Vector2f headPos = lerp(startHeadWorld, endHeadWorld, t);

        sf::CircleShape shieldBubble(m_cellSize * 0.95f);
        shieldBubble.setOrigin(m_cellSize * 0.95f, m_cellSize * 0.95f);
        shieldBubble.setPosition(headPos);
        shieldBubble.setFillColor(sf::Color(0, 220, 255, 50));
        shieldBubble.setOutlineThickness(2.5f);
        shieldBubble.setOutlineColor(sf::Color(0, 240, 255, 220));

        target.draw(shieldBubble, glowStates);
    }
}

void Snake::grow(int count) {
    m_pendingGrowth += count;
}

void Snake::shrink(int count) {
    for (int i = 0; i < count; ++i) {
        if (m_bodyGrid.size() > 2) {
            m_bodyGrid.pop_back();
            if (m_prevBodyGrid.size() > 2) {
                m_prevBodyGrid.pop_back();
            }
        }
    }
    m_cachedOccupiedCells.assign(m_bodyGrid.begin(), m_bodyGrid.end());
}

void Snake::applyPowerup(FoodType type) {
    switch (type) {
        case FoodType::SpeedBoost:
            m_speedBoostTimer = 6.0f; // 6 seconds of speed boost
            break;
        case FoodType::DoublePoints:
            m_doublePointsTimer = 8.0f; // 8 seconds of 2x points
            break;
        case FoodType::Shrink:
            shrink(2);
            break;
        case FoodType::Shield:
            m_shieldActive = true;
            m_shieldTimer = 10.0f; // 10 seconds of shield
            break;
        default:
            break;
    }
}

bool Snake::checkSelfCollision() const {
    if (m_bodyGrid.size() < 4) return false;
    sf::Vector2i head = m_bodyGrid.front();
    for (size_t i = 1; i < m_bodyGrid.size(); ++i) {
        if (m_bodyGrid[i] == head) {
            return true;
        }
    }
    return false;
}

bool Snake::checkWallCollision(sf::Vector2i gridBounds) const {
    sf::Vector2i head = m_bodyGrid.front();
    return (head.x < 0 || head.x >= gridBounds.x || head.y < 1 || head.y >= gridBounds.y); // Y=0 reserved for HUD
}

sf::Vector2i Snake::getHeadGridPos() const {
    return m_bodyGrid.front();
}

sf::Vector2f Snake::getHeadWorldPos() const {
    sf::Vector2i curHeadCell = m_bodyGrid.front();
    sf::Vector2i prevHeadCell = m_prevBodyGrid.empty() ? curHeadCell : m_prevBodyGrid.front();

    float t = std::min(1.0f, std::max(0.0f, m_interpolationFactor));

    sf::Vector2f startHeadWorld(prevHeadCell.x * m_cellSize + m_cellSize * 0.5f, prevHeadCell.y * m_cellSize + m_cellSize * 0.5f);
    sf::Vector2f endHeadWorld(curHeadCell.x * m_cellSize + m_cellSize * 0.5f, curHeadCell.y * m_cellSize + m_cellSize * 0.5f);

    return lerp(startHeadWorld, endHeadWorld, t);
}

const std::vector<sf::Vector2i>& Snake::getBodyGridCells() const {
    return m_cachedOccupiedCells;
}

bool Snake::isAlive() const {
    return m_alive;
}

void Snake::setAlive(bool alive) {
    m_alive = alive;
}

bool Snake::isShieldActive() const {
    return m_shieldActive;
}

void Snake::consumeShield() {
    m_shieldActive = false;
    m_shieldTimer = 0.0f;
}

bool Snake::isSpeedBoostActive() const {
    return m_speedBoostTimer > 0.0f;
}

bool Snake::isDoublePointsActive() const {
    return m_doublePointsTimer > 0.0f;
}

float Snake::getSpeedBoostTimeRemaining() const {
    return m_speedBoostTimer;
}

float Snake::getDoublePointsTimeRemaining() const {
    return m_doublePointsTimer;
}

float Snake::getShieldTimeRemaining() const {
    return m_shieldTimer;
}
