#include "Game.h"
#include <fstream>
#include <iostream>
#include <cmath>
#include <sstream>
#include <iomanip>

Game::Game()
    : m_window(sf::VideoMode(1280, 720), "CyberSerpent - Modern 2D Neon Arcade", sf::Style::Titlebar | sf::Style::Close),
      m_gridBounds(32, 18),
      m_cellSize(40.0f),
      m_state(GameState::Menu),
      m_score(0),
      m_highScore(0),
      m_multiplier(1),
      m_comboCount(0),
      m_comboTimer(0.0f),
      m_newHighScore(false),
      m_fontLoaded(false),
      m_gridAnimTimer(0.0f),
      m_ambientDustTimer(0.0f) {

    m_window.setFramerateLimit(60);
    m_window.setVerticalSyncEnabled(true);

    loadFont();
    loadHighScore();
    resetGame();
}

void Game::loadFont() {
    // List of common system font locations across OS platforms
    std::vector<std::string> fontPaths = {
        "C:/Windows/Fonts/consola.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/Library/Fonts/Arial.ttf",
        "/System/Library/Fonts/Helvetica.ttc"
    };

    for (const auto& path : fontPaths) {
        if (m_font.loadFromFile(path)) {
            m_fontLoaded = true;
            std::cout << "[Game] Loaded system font: " << path << std::endl;
            break;
        }
    }

    if (!m_fontLoaded) {
        std::cout << "[Game] System font not found. Using fallback text graphics." << std::endl;
    }
}

void Game::loadHighScore() {
    std::ifstream file("highscore.txt");
    if (file.is_open()) {
        file >> m_highScore;
        file.close();
    } else {
        m_highScore = 0;
    }
}

void Game::saveHighScore() {
    std::ofstream file("highscore.txt");
    if (file.is_open()) {
        file << m_highScore;
        file.close();
    }
}

void Game::resetGame() {
    m_score = 0;
    m_multiplier = 1;
    m_comboCount = 0;
    m_comboTimer = 0.0f;
    m_newHighScore = false;

    m_snake.reset(sf::Vector2i(m_gridBounds.x / 2, m_gridBounds.y / 2), 4);
    spawnRandomFood();
    m_particles.clear();
}

void Game::spawnRandomFood() {
    // 25% chance of spawning a special powerup food
    int chance = std::rand() % 100;
    FoodType type = FoodType::Normal;

    if (chance < 8) type = FoodType::SpeedBoost;
    else if (chance < 16) type = FoodType::DoublePoints;
    else if (chance < 21) type = FoodType::Shrink;
    else if (chance < 25) type = FoodType::Shield;

    m_food.spawn(m_gridBounds, m_snake.getBodyGridCells(), type);
}

void Game::run() {
    sf::Clock clock;

    while (m_window.isOpen()) {
        float dt = clock.restart().asSeconds();

        // Clamp extreme delta time (e.g. window dragging) to prevent physics glitches
        dt = std::min(dt, 0.05f);

        processEvents();
        update(dt);
        render();
    }
}

void Game::processEvents() {
    sf::Event event;
    while (m_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            m_window.close();
        } else if (event.type == sf::Event::KeyPressed) {
            sf::Keyboard::Key key = event.key.code;

            if (m_state == GameState::Menu) {
                if (key == sf::Keyboard::Enter || key == sf::Keyboard::Space) {
                    m_soundManager.playSound(SoundEffect::ButtonClick);
                    m_state = GameState::Playing;
                    resetGame();
                } else if (key == sf::Keyboard::Escape) {
                    m_window.close();
                }
            } else if (m_state == GameState::Playing) {
                if (key == sf::Keyboard::P || key == sf::Keyboard::Escape) {
                    m_soundManager.playSound(SoundEffect::ButtonClick);
                    m_state = GameState::Paused;
                } else {
                    m_snake.handleInput(key);
                }
            } else if (m_state == GameState::Paused) {
                if (key == sf::Keyboard::P || key == sf::Keyboard::Escape || key == sf::Keyboard::Space) {
                    m_soundManager.playSound(SoundEffect::ButtonClick);
                    m_state = GameState::Playing;
                } else if (key == sf::Keyboard::M) {
                    m_soundManager.playSound(SoundEffect::ButtonClick);
                    m_state = GameState::Menu;
                }
            } else if (m_state == GameState::GameOver) {
                if (key == sf::Keyboard::R || key == sf::Keyboard::Enter || key == sf::Keyboard::Space) {
                    m_soundManager.playSound(SoundEffect::ButtonClick);
                    m_state = GameState::Playing;
                    resetGame();
                } else if (key == sf::Keyboard::M || key == sf::Keyboard::Escape) {
                    m_soundManager.playSound(SoundEffect::ButtonClick);
                    m_state = GameState::Menu;
                }
            }
        }
    }
}

void Game::update(float dt) {
    m_gridAnimTimer += dt;

    // Spawn ambient neon dust particles
    m_ambientDustTimer += dt;
    if (m_ambientDustTimer >= 0.15f) {
        m_ambientDustTimer = 0.0f;
        m_particles.emitAmbientDust(sf::FloatRect(0.0f, 0.0f, 1280.0f, 720.0f), 1);
    }

    m_particles.update(dt);

    if (m_state == GameState::Playing) {
        // Combo decay timer
        if (m_comboTimer > 0.0f) {
            m_comboTimer -= dt;
            if (m_comboTimer <= 0.0f) {
                m_comboCount = 0;
                m_multiplier = 1;
            }
        }

        m_snake.update(dt, m_gridBounds);
        m_food.update(dt);

        // Respawn food if rare food expires
        if (m_food.isExpired()) {
            spawnRandomFood();
        }

        handleCollisions();
    }
}

void Game::handleCollisions() {
    sf::Vector2i headPos = m_snake.getHeadGridPos();

    // 1. Food Collision
    if (headPos == m_food.getGridPosition() && m_food.isActive()) {
        sf::Vector2f foodWorld = m_food.getWorldPosition();
        sf::Color foodColor = m_food.getColor();
        FoodType type = m_food.getType();

        // Increment combo and multiplier
        m_comboCount++;
        m_comboTimer = 4.0f; // 4 second combo window
        m_multiplier = std::min(8, 1 + m_comboCount / 3);

        // Calculate score
        int basePoints = m_food.getPoints();
        int finalPoints = basePoints * m_multiplier;
        if (m_snake.isDoublePointsActive()) {
            finalPoints *= 2;
        }

        m_score += finalPoints;

        // Check high score
        if (m_score > m_highScore) {
            m_highScore = m_score;
            m_newHighScore = true;
            saveHighScore();
        }

        // Apply food effects
        if (type == FoodType::Normal) {
            m_snake.grow(1);
            m_soundManager.playSound(SoundEffect::EatNormal);
            m_particles.emitFoodBurst(foodWorld, foodColor, 30);
        } else {
            m_snake.applyPowerup(type);
            m_soundManager.playSound(SoundEffect::EatPowerup);
            m_particles.emitPowerupSparkles(foodWorld, foodColor, 45);
        }

        spawnRandomFood();
    }

    // 2. Wall & Self Collision
    bool wallHit = m_snake.checkWallCollision(m_gridBounds);
    bool selfHit = m_snake.checkSelfCollision();

    if (wallHit || selfHit) {
        if (m_snake.isShieldActive()) {
            // Shield protects snake from one fatal hit!
            m_snake.consumeShield();
            m_soundManager.playSound(SoundEffect::ShieldBlock);
            m_particles.emitPowerupSparkles(m_snake.getHeadWorldPos(), sf::Color(0, 220, 255), 50);

            // If wall hit with shield, wrap position inside grid
            if (wallHit) {
                sf::Vector2i currentHead = m_snake.getHeadGridPos();
                sf::Vector2i wrappedHead = currentHead;

                if (wrappedHead.x < 0) wrappedHead.x = m_gridBounds.x - 1;
                else if (wrappedHead.x >= m_gridBounds.x) wrappedHead.x = 0;

                if (wrappedHead.y < 1) wrappedHead.y = m_gridBounds.y - 1;
                else if (wrappedHead.y >= m_gridBounds.y) wrappedHead.y = 1;

                m_snake.reset(wrappedHead, static_cast<int>(m_snake.getBodyGridCells().size()));
            }
        } else {
            // Death sequence
            m_snake.setAlive(false);
            m_soundManager.playSound(SoundEffect::Die);
            m_particles.emitDeathExplosion(m_snake.getHeadWorldPos(), sf::Color(0, 255, 255), 130);
            m_state = GameState::GameOver;
        }
    }
}

void Game::render() {
    m_window.clear(sf::Color(10, 10, 18)); // Deep Cyber Dark Blue

    renderBackground();

    if (m_state == GameState::Playing || m_state == GameState::Paused || m_state == GameState::GameOver) {
        m_food.render(m_window);
        m_snake.render(m_window);
    }

    // Render particles above entities with additive blending
    m_particles.render(m_window);

    // Render HUD and UI state overlays
    if (m_state == GameState::Playing || m_state == GameState::Paused) {
        renderHUD();
    }

    if (m_state == GameState::Menu) {
        renderMenu();
    } else if (m_state == GameState::Paused) {
        renderPauseScreen();
    } else if (m_state == GameState::GameOver) {
        renderGameOverScreen();
    }

    m_window.display();
}

void Game::renderBackground() {
    // Animated glowing grid lines
    sf::RenderStates gridStates;
    gridStates.blendMode = sf::BlendAdd;

    float gridOffset = std::fmod(m_gridAnimTimer * 15.0f, m_cellSize);

    // Draw vertical grid lines
    for (int x = 0; x <= m_gridBounds.x; ++x) {
        float posX = x * m_cellSize;
        sf::Vertex line[] = {
            sf::Vertex(sf::Vector2f(posX, m_cellSize), sf::Color(0, 180, 255, 22)),
            sf::Vertex(sf::Vector2f(posX, m_gridBounds.y * m_cellSize), sf::Color(0, 180, 255, 22))
        };
        m_window.draw(line, 2, sf::Lines, gridStates);
    }

    // Draw horizontal grid lines
    for (int y = 1; y <= m_gridBounds.y; ++y) {
        float posY = y * m_cellSize;
        sf::Vertex line[] = {
            sf::Vertex(sf::Vector2f(0.0f, posY), sf::Color(0, 180, 255, 22)),
            sf::Vertex(sf::Vector2f(m_gridBounds.x * m_cellSize, posY), sf::Color(0, 180, 255, 22))
        };
        m_window.draw(line, 2, sf::Lines, gridStates);
    }

    // Outer neon boundary border box
    sf::RectangleShape boundaryBox(sf::Vector2f(m_gridBounds.x * m_cellSize - 8.0f, (m_gridBounds.y - 1) * m_cellSize - 8.0f));
    boundaryBox.setPosition(4.0f, m_cellSize + 4.0f);
    boundaryBox.setFillColor(sf::Color::Transparent);
    boundaryBox.setOutlineThickness(3.0f);
    boundaryBox.setOutlineColor(sf::Color(0, 255, 255, 120));
    m_window.draw(boundaryBox, gridStates);
}

void Game::drawGlowingText(const std::string& str, sf::Vector2f pos, unsigned int size, sf::Color color, bool center) {
    if (m_fontLoaded) {
        sf::Text text;
        text.setFont(m_font);
        text.setString(str);
        text.setCharacterSize(size);

        if (center) {
            sf::FloatRect bounds = text.getLocalBounds();
            text.setOrigin(bounds.left + bounds.width * 0.5f, bounds.top + bounds.height * 0.5f);
        }

        // Render outer glow pass
        sf::Text glowText = text;
        glowText.setFillColor(sf::Color(color.r, color.g, color.b, 90));
        
        sf::RenderStates glowStates;
        glowStates.blendMode = sf::BlendAdd;

        for (int dx = -2; dx <= 2; dx += 2) {
            for (int dy = -2; dy <= 2; dy += 2) {
                if (dx != 0 || dy != 0) {
                    glowText.setPosition(pos + sf::Vector2f(static_cast<float>(dx), static_cast<float>(dy)));
                    m_window.draw(glowText, glowStates);
                }
            }
        }

        text.setPosition(pos);
        text.setFillColor(color);
        m_window.draw(text);

    } else {
        // High-contrast fallback text box indicator
        sf::RectangleShape box;
        box.setSize(sf::Vector2f(str.length() * (size * 0.6f), size * 1.2f));
        if (center) {
            box.setOrigin(box.getSize() * 0.5f);
        }
        box.setPosition(pos);
        box.setFillColor(sf::Color(15, 25, 40, 220));
        box.setOutlineThickness(2.0f);
        box.setOutlineColor(color);
        m_window.draw(box);
    }
}

void Game::drawNeonBox(sf::FloatRect bounds, sf::Color outlineColor, sf::Color fillColor) {
    sf::RectangleShape box(sf::Vector2f(bounds.width, bounds.height));
    box.setPosition(bounds.left, bounds.top);
    box.setFillColor(fillColor);
    box.setOutlineThickness(2.5f);
    box.setOutlineColor(outlineColor);
    m_window.draw(box);

    // Glowing outline pass
    sf::RenderStates glowStates;
    glowStates.blendMode = sf::BlendAdd;

    sf::RectangleShape glowBox = box;
    glowBox.setFillColor(sf::Color::Transparent);
    glowBox.setOutlineThickness(5.0f);
    glowBox.setOutlineColor(sf::Color(outlineColor.r, outlineColor.g, outlineColor.b, 80));
    m_window.draw(glowBox, glowStates);
}

void Game::renderHUD() {
    // Top HUD Glassmorphism Background Panel
    sf::RectangleShape hudPanel(sf::Vector2f(1280.0f, m_cellSize));
    hudPanel.setPosition(0.0f, 0.0f);
    hudPanel.setFillColor(sf::Color(8, 12, 22, 230));
    hudPanel.setOutlineThickness(1.5f);
    hudPanel.setOutlineColor(sf::Color(0, 220, 255, 100));
    m_window.draw(hudPanel);

    std::stringstream ss;
    ss << "SCORE: " << m_score << "   HIGH SCORE: " << m_highScore;
    if (m_multiplier > 1) {
        ss << "   MULT: x" << m_multiplier;
    }

    drawGlowingText(ss.str(), sf::Vector2f(20.0f, 10.0f), 20, sf::Color(0, 255, 255));

    // Render Active Power-Up Indicators on Right Side of HUD
    float badgeX = 850.0f;

    if (m_snake.isSpeedBoostActive()) {
        std::stringstream pss;
        pss << "SPEED " << std::fixed << std::setprecision(1) << m_snake.getSpeedBoostTimeRemaining() << "s";
        drawNeonBox(sf::FloatRect(badgeX, 5.0f, 125.0f, 30.0f), sf::Color(255, 230, 0), sf::Color(40, 35, 0, 180));
        drawGlowingText(pss.str(), sf::Vector2f(badgeX + 10.0f, 10.0f), 14, sf::Color(255, 230, 0));
        badgeX += 135.0f;
    }

    if (m_snake.isDoublePointsActive()) {
        std::stringstream pss;
        pss << "2X PTS " << std::fixed << std::setprecision(1) << m_snake.getDoublePointsTimeRemaining() << "s";
        drawNeonBox(sf::FloatRect(badgeX, 5.0f, 125.0f, 30.0f), sf::Color(170, 0, 255), sf::Color(30, 0, 45, 180));
        drawGlowingText(pss.str(), sf::Vector2f(badgeX + 10.0f, 10.0f), 14, sf::Color(200, 100, 255));
        badgeX += 135.0f;
    }

    if (m_snake.isShieldActive()) {
        std::stringstream pss;
        pss << "SHIELD " << std::fixed << std::setprecision(1) << m_snake.getShieldTimeRemaining() << "s";
        drawNeonBox(sf::FloatRect(badgeX, 5.0f, 125.0f, 30.0f), sf::Color(0, 220, 255), sf::Color(0, 35, 45, 180));
        drawGlowingText(pss.str(), sf::Vector2f(badgeX + 10.0f, 10.0f), 14, sf::Color(0, 240, 255));
    }
}

void Game::renderMenu() {
    // Title Panel Box
    drawNeonBox(sf::FloatRect(340.0f, 150.0f, 600.0f, 420.0f), sf::Color(0, 255, 255), sf::Color(10, 15, 28, 240));

    drawGlowingText("CYBER SERPENT", sf::Vector2f(640.0f, 220.0f), 48, sf::Color(0, 255, 255), true);
    drawGlowingText("MODERN 2D NEON ARCADE", sf::Vector2f(640.0f, 275.0f), 20, sf::Color(255, 0, 180), true);

    float pulse = (std::sin(m_gridAnimTimer * 5.0f) + 1.0f) * 0.5f;
    sf::Color startColor = sf::Color(255, 230, 0, static_cast<sf::Uint8>(180 + 75 * pulse));

    drawGlowingText("PRESS ENTER TO START", sf::Vector2f(640.0f, 360.0f), 26, startColor, true);

    // Controls Guide Box
    drawGlowingText("CONTROLS:", sf::Vector2f(640.0f, 430.0f), 18, sf::Color(0, 220, 255), true);
    drawGlowingText("MOVE: WASD / ARROW KEYS", sf::Vector2f(640.0f, 465.0f), 16, sf::Color(200, 220, 255), true);
    drawGlowingText("PAUSE: P  |  QUIT: ESC", sf::Vector2f(640.0f, 495.0f), 16, sf::Color(200, 220, 255), true);
}

void Game::renderPauseScreen() {
    // Semi-transparent dim background overlay
    sf::RectangleShape dimOverlay(sf::Vector2f(1280.0f, 720.0f));
    dimOverlay.setFillColor(sf::Color(5, 8, 15, 180));
    m_window.draw(dimOverlay);

    drawNeonBox(sf::FloatRect(440.0f, 240.0f, 400.0f, 240.0f), sf::Color(255, 230, 0), sf::Color(15, 18, 30, 245));

    drawGlowingText("GAME PAUSED", sf::Vector2f(640.0f, 300.0f), 36, sf::Color(255, 230, 0), true);
    drawGlowingText("PRESS P / SPACE TO RESUME", sf::Vector2f(640.0f, 370.0f), 20, sf::Color(0, 255, 255), true);
    drawGlowingText("PRESS M FOR MENU", sf::Vector2f(640.0f, 410.0f), 18, sf::Color(255, 0, 180), true);
}

void Game::renderGameOverScreen() {
    // Semi-transparent dim background overlay
    sf::RectangleShape dimOverlay(sf::Vector2f(1280.0f, 720.0f));
    dimOverlay.setFillColor(sf::Color(12, 4, 10, 210));
    m_window.draw(dimOverlay);

    drawNeonBox(sf::FloatRect(360.0f, 180.0f, 560.0f, 380.0f), sf::Color(255, 0, 120), sf::Color(20, 10, 20, 245));

    drawGlowingText("SYSTEM CRASH", sf::Vector2f(640.0f, 240.0f), 44, sf::Color(255, 0, 120), true);

    std::stringstream ssScore;
    ssScore << "FINAL SCORE: " << m_score;
    drawGlowingText(ssScore.str(), sf::Vector2f(640.0f, 310.0f), 26, sf::Color(0, 255, 255), true);

    if (m_newHighScore) {
        drawGlowingText("NEW HIGH SCORE!", sf::Vector2f(640.0f, 355.0f), 22, sf::Color(255, 230, 0), true);
    } else {
        std::stringstream ssHigh;
        ssHigh << "BEST SCORE: " << m_highScore;
        drawGlowingText(ssHigh.str(), sf::Vector2f(640.0f, 355.0f), 20, sf::Color(180, 200, 255), true);
    }

    drawGlowingText("PRESS R TO RESTART", sf::Vector2f(640.0f, 430.0f), 24, sf::Color(0, 255, 120), true);
    drawGlowingText("PRESS M FOR MAIN MENU", sf::Vector2f(640.0f, 475.0f), 18, sf::Color(255, 0, 180), true);
}
