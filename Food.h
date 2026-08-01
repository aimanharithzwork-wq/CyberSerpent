#ifndef FOOD_H
#define FOOD_H

#include <SFML/Graphics.hpp>
#include <vector>

enum class FoodType {
    Normal,
    SpeedBoost,
    DoublePoints,
    Shrink,
    Shield
};

class Food {
public:
    Food();
    ~Food() = default;

    void spawn(sf::Vector2i gridBounds, const std::vector<sf::Vector2i>& occupiedCells, FoodType typeOverride = FoodType::Normal);
    void update(float dt);
    void render(sf::RenderTarget& target) const;

    sf::Vector2i getGridPosition() const;
    sf::Vector2f getWorldPosition() const;
    FoodType getType() const;
    int getPoints() const;
    bool isExpired() const;
    bool isActive() const;
    sf::Color getColor() const;

private:
    sf::Vector2i m_gridPosition;
    sf::Vector2f m_worldPosition;
    FoodType m_type;
    float m_pulseTimer;
    float m_durationTimer;
    float m_maxDuration;
    bool m_active;
    float m_cellSize;
};

#endif // FOOD_H
