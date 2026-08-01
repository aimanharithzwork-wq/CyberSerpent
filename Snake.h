#ifndef SNAKE_H
#define SNAKE_H

#include <SFML/Graphics.hpp>
#include <deque>
#include <vector>
#include "Food.h"

class Snake {
public:
    Snake();
    ~Snake() = default;

    void reset(sf::Vector2i startPos, int initialLength = 4);
    void handleInput(sf::Keyboard::Key key);
    void update(float dt, sf::Vector2i gridBounds);
    void render(sf::RenderTarget& target) const;

    void grow(int count = 1);
    void shrink(int count = 1);
    void applyPowerup(FoodType type);

    bool checkSelfCollision() const;
    bool checkWallCollision(sf::Vector2i gridBounds) const;

    sf::Vector2i getHeadGridPos() const;
    sf::Vector2f getHeadWorldPos() const;
    const std::vector<sf::Vector2i>& getBodyGridCells() const;

    bool isAlive() const;
    void setAlive(bool alive);

    bool isShieldActive() const;
    void consumeShield();

    bool isSpeedBoostActive() const;
    bool isDoublePointsActive() const;

    float getSpeedBoostTimeRemaining() const;
    float getDoublePointsTimeRemaining() const;
    float getShieldTimeRemaining() const;

private:
    std::deque<sf::Vector2i> m_bodyGrid;
    std::deque<sf::Vector2i> m_prevBodyGrid;

    sf::Vector2i m_currentDir;
    sf::Vector2i m_nextDir;

    float m_moveTimer;
    float m_baseMoveInterval;
    float m_moveInterval;
    float m_interpolationFactor;
    float m_cellSize;
    int m_pendingGrowth;

    bool m_alive;

    // Powerup state timers
    float m_speedBoostTimer;
    float m_doublePointsTimer;
    float m_shieldTimer;
    bool m_shieldActive;

    // Cached grid vector for collision lookup
    std::vector<sf::Vector2i> m_cachedOccupiedCells;
};

#endif // SNAKE_H
