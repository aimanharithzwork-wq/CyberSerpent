#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Snake.h"
#include "Food.h"
#include "ParticleSystem.h"
#include "SoundManager.h"

enum class GameState {
    Menu,
    Playing,
    Paused,
    GameOver
};

class Game {
public:
    Game();
    ~Game() = default;

    void run();

private:
    void processEvents();
    void update(float dt);
    void render();

    void resetGame();
    void handleCollisions();
    void spawnRandomFood();

    void loadHighScore();
    void saveHighScore();
    void loadFont();

    // Rendering Helpers
    void renderBackground();
    void renderHUD();
    void renderMenu();
    void renderPauseScreen();
    void renderGameOverScreen();

    void drawGlowingText(const std::string& str, sf::Vector2f pos, unsigned int size, sf::Color color, bool center = false);
    void drawNeonBox(sf::FloatRect bounds, sf::Color outlineColor, sf::Color fillColor);

    // SFML Core
    sf::RenderWindow m_window;
    sf::Vector2i m_gridBounds;
    float m_cellSize;

    // Game Objects
    Snake m_snake;
    Food m_food;
    ParticleSystem m_particles;
    SoundManager m_soundManager;

    // State & Scoring
    GameState m_state;
    int m_score;
    int m_highScore;
    int m_multiplier;
    int m_comboCount;
    float m_comboTimer;
    bool m_newHighScore;

    // Font
    sf::Font m_font;
    bool m_fontLoaded;

    // Visual Background Effects
    float m_gridAnimTimer;
    float m_ambientDustTimer;
};

#endif // GAME_H
