#ifndef GAME_H
#define GAME_H

// Ibrahim Azhar 22i-0928
// Usman Haroon 22i-1177
// Muhammad Abbas 22i-1409
// Data Structures Project

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Player.h"
#include "MazeGenerator.h"
#include "PathFinder.h"
#include "Inventory.h"
#include "Menu.h"
#include "Enemy.h"
using namespace sf;
using namespace std;

class Game {
private:
    static const int MAX_ENEMIES = 2;
    Music backgroundMusic;
    Font gameFont;
    RenderWindow window;
    MazeGenerator mazeGenerator;
    Player player;
    Inventory inventory;
    Enemy enemies[MAX_ENEMIES];
    bool isGamePaused;
    bool isMenuActive;
    Pathfinder pathfinder;
    int totalPathLength = 1;
    float currentProgress;
    Menu menu;
    bool toggleReady = true;

    void processCollisions() {
        for (int i = 0; i < MAX_ENEMIES; ++i) {
            if (enemies[i].isAlive() && player.isAlive()) {
                if (player.getShape().getGlobalBounds().intersects(enemies[i].getShape().getGlobalBounds())) {
                    player.attack(enemies[i]);
                    if (enemies[i].isAlive()) {  // If the enemy is still alive after the attack
                        player.receiveDamage(5);  // Simulated enemy attack response
                    }
                }
            }
        }
    }

    void updateEnemies() {
        for (int i = 0; i < MAX_ENEMIES; ++i) {
            if (enemies[i].isAlive()) {
                enemies[i].move(mazeGenerator);
            }
        }
    }

    float calculateProgress() {
        Vector2i playerPos = player.getPosition();
        Vector2i endPoint = mazeGenerator.getEndPoint();
        int remainingPathLength = pathfinder.findPath(mazeGenerator.getMazeData(), mazeGenerator.getWidth(), mazeGenerator.getHeight(), playerPos, endPoint);
        if (remainingPathLength == INT_MAX) {
            cout << "No valid path to endpoint. Progress bar will not move." << endl;
            return 0.0f; // This ensures the progress bar shows no progress.
        }
        return 1.0f - (static_cast<float>(remainingPathLength) / totalPathLength);
    }

    void drawEnemyHealthBars(RenderWindow& window) {
        for (int i = 0; i < MAX_ENEMIES; ++i) {
            if (enemies[i].isAlive() && enemies[i].isVisible) {
                // Calculate the position for the enemy health bar
                Vector2f enemyPos = enemies[i].getShape().getPosition();
                Vector2f healthBarPos(enemyPos.x, enemyPos.y - 10); // Position the health bar above the enemy
                // Calculate the health percentage for the enemy
                float healthPercent = static_cast<float>(enemies[i].getHealth()) / 50;

                // Draw the background of the health bar
                RectangleShape healthBackground(Vector2f(30, 5));
                healthBackground.setPosition(healthBarPos);
                healthBackground.setFillColor(Color(128, 128, 128)); // Grey
                window.draw(healthBackground);

                // Draw the actual health bar based on health percentage
                RectangleShape healthBar(Vector2f(30 * healthPercent, 5));
                healthBar.setPosition(healthBarPos);
                healthBar.setFillColor(Color::Red);
                window.draw(healthBar);
            }
        }
    }

    void drawBars(RenderWindow& window, float progress) {
        //cout << "Drawing health bar with health: " << player.getHealth() << endl; // Debug output
        // Common dimensions for both health and progress bars
        float barWidth = window.getSize().x; // Full width of the window
        float barHeight = 20.0f; // Height of the bars

        // Calculate positions for both bars
        float yPosProgressBar = window.getSize().y - barHeight; // Directly at the bottom of the window for progress bar
        float yPosHealthBar = yPosProgressBar - barHeight - 5.0f; // Position health bar directly above the progress bar with a 5px gap

        // Draw the health bar
        RectangleShape healthBarBackground(Vector2f(barWidth, barHeight));
        healthBarBackground.setPosition(0, yPosHealthBar);
        healthBarBackground.setFillColor(Color(128, 128, 128)); // Grey background
        window.draw(healthBarBackground);

        RectangleShape healthBar(Vector2f(barWidth * (player.getHealth() / 100.0f), barHeight));
        healthBar.setPosition(0, yPosHealthBar);
        healthBar.setFillColor(Color::Red); // Red health bar
        window.draw(healthBar);

        // Health bar text
        Font font; // Make sure this font is loaded or managed correctly in your class
        if (!font.loadFromFile("sansation.ttf")) {
            cout << "Error loading font!" << endl; // Handle the error appropriately
        }
        Text healthText;
        healthText.setFont(font);
        healthText.setString("Health: " + to_string(static_cast<int>(player.getHealth())));
        healthText.setCharacterSize(15); // Set the character size
        healthText.setFillColor(Color::White);
        healthText.setPosition(10, yPosHealthBar); // Position text on the health bar
        window.draw(healthText);

        // Draw the progress bar
        RectangleShape progressBarBackground(Vector2f(barWidth, barHeight));
        progressBarBackground.setPosition(0, yPosProgressBar);
        progressBarBackground.setFillColor(Color(128, 128, 128)); // Grey background
        window.draw(progressBarBackground);

        RectangleShape progressBar(Vector2f(barWidth * progress, barHeight));
        progressBar.setPosition(0, yPosProgressBar);
        progressBar.setFillColor(Color::Green); // Green progress bar
        window.draw(progressBar);

        // Progress bar text
        Text progressText;
        progressText.setFont(font);
        progressText.setString("Progress: " + to_string(static_cast<int>(progress * 100)) + "%");
        progressText.setCharacterSize(15); // Set the character size
        progressText.setFillColor(Color::White);
        progressText.setPosition(10, yPosProgressBar); // Position text on the progress bar
        window.draw(progressText);
    }

    void drawInstructions(RenderWindow& window) {
        // Load instructions texture or use text to display instructions
        Font font = gameFont;
        Text instructions;
        instructions.setFont(font);
        instructions.setString("Use arrow keys to navigate the maze.\nPress 'I' to toggle inventory.\nPress 'ESC' to return to the menu.");
        instructions.setCharacterSize(24);
        instructions.setFillColor(Color::White);
        instructions.setPosition(10, 50); // Adjust the position as necessary

        window.draw(instructions);
    }

    Vector2i findValidEndPoint(int** maze, int width, int height, Vector2i start) {
        int minDistanceFromStart = 10; // Set a minimum distance from the start position for the end point
        Vector2i endPoint(-1, -1); // Initialize as invalid

        for (int i = 0; i < height; ++i) {
            for (int j = 0; j < width; ++j) {
                int distance = abs(j - start.x) + abs(i - start.y); // Manhattan distance
                if (maze[i][j] == 0 && distance > minDistanceFromStart) {
                    // If it's an open space and sufficiently far from the start point, set as end point.
                    endPoint = Vector2i(j, i);
                    minDistanceFromStart = distance; // Update to find the farthest open space
                }
            }
        }

        return endPoint; // This might still be (-1, -1) if no valid endpoint was found
    }

    void displayPlayerHealth() {
        Text healthText;
        Font font;
        if (font.loadFromFile("sansation.ttf")) {
            healthText.setFont(font);
            healthText.setString("Health: " + to_string(player.getHealth()));
            healthText.setCharacterSize(24);
            healthText.setFillColor(Color::White);
            healthText.setPosition(10, 20);
            window.draw(healthText);
        }
    }

public:
    Game() : window(VideoMode(600, 650), "Enchanted Labyrinth Explorer"),
        mazeGenerator(30, 30), player(inventory), menu(window), // Initialize menu with window reference
        isGamePaused(false), isMenuActive(true), currentProgress(0.0f) {

        gameFont.loadFromFile("sansation.ttf");

        backgroundMusic.openFromFile("Epic.mp3");

        // Play the music
        backgroundMusic.setLoop(true);  // Make the music loop
        backgroundMusic.play();

        // Start Point
        Vector2f startPosition = mazeGenerator.getStartPosition();
        player.setPosition(startPosition);
        Vector2i startPoint = Vector2i(static_cast<int>(startPosition.x), static_cast<int>(startPosition.y));
        cout << "Start Point: " << startPoint.x << ", " << startPoint.y << endl;

        // End Point
        Vector2i endPoint = mazeGenerator.findEndPoint(startPoint); // Use the newly created method
        if (endPoint.x != -1 && endPoint.y != -1) {
            mazeGenerator.setEndPoint(endPoint);
            cout << "End Point: " << endPoint.x << ", " << endPoint.y << endl;

            // Calculate total path length
            totalPathLength = pathfinder.findPath(mazeGenerator.getMazeData(), mazeGenerator.getWidth(), mazeGenerator.getHeight(), startPoint, endPoint);
            if (totalPathLength <= 0 || totalPathLength == INT_MAX) {
                cout << "Error: Invalid total path length calculated." << endl;
            }
        }
        else {
            cout << "Failed to find a valid end point." << endl;
            // Handle the error, for instance by regenerating the maze or selecting a different end point
        }
        cout << "TotalPathLength: " << totalPathLength << endl;
        // Call this method after the maze is generated and right after the start and end points are set
        //mazeGenerator.printMaze(mazeGenerator.getMazeData(), mazeGenerator.getWidth(), mazeGenerator.getHeight());
    }

    void initializeEnemies() {
        for (int i = 0; i < MAX_ENEMIES; ++i) {
            int x, y;
            do {
                x = rand() % mazeGenerator.getWidth();
                y = rand() % mazeGenerator.getHeight();
            } while (mazeGenerator.isWall(x, y));
            enemies[i].setPosition(x, y);
        }
    }

    void initializeGame() {
        // Start or reset game logic
        Vector2f startPosition = mazeGenerator.getStartPosition();
        player.setPosition(startPosition);
        Vector2i startPoint = Vector2i(static_cast<int>(startPosition.x), static_cast<int>(startPosition.y));
        Vector2i endPoint = mazeGenerator.findEndPoint(startPoint);
        if (endPoint.x != -1 && endPoint.y != -1) {
            mazeGenerator.setEndPoint(endPoint);
            totalPathLength = pathfinder.findPath(mazeGenerator.getMazeData(), mazeGenerator.getWidth(), mazeGenerator.getHeight(), startPoint, endPoint);
        }
        isGamePaused = false; // Ensure the game is marked as active
    }

    void handleMenuEvent(Event& event) {
        if (event.type == Event::KeyPressed) {
            switch (event.key.code) {
            case Keyboard::Up:
                menu.moveUp();
                break;
            case Keyboard::Down:
                menu.moveDown();
                break;
            case Keyboard::Return:
                if (menu.getSelectedOption() == 0) { // Play selected
                    isMenuActive = false;
                    initializeGame(); // Initialize or reset the game components
                    initializeEnemies();
                }
                else if (menu.getSelectedOption() == 1) { // Instructions selected
                    menu.activateInstructions();
                }
                break;
            case Keyboard::Escape:
                if (menu.isInstructionsActive()) {
                    menu.deactivateInstructions();
                }
                break;
            }
        }
    }

    void handleGameEvent(Event& event) {
        if (event.type == Event::KeyPressed) {
            //cout << "Key Pressed: " << event.key.code << endl;
            if (event.key.code == Keyboard::I) {
                if (toggleReady) {
                    toggleInventory();
                    toggleReady = false; // Disable further toggling until key is released
                }
            }
            else if (!isGamePaused) {
                // Only handle movement keys if the game is not paused
                switch (event.key.code) {
                case Keyboard::Up: player.move(0, -1, mazeGenerator); break;
                case Keyboard::Down: player.move(0, 1, mazeGenerator); break;
                case Keyboard::Left: player.move(-1, 0, mazeGenerator); break;
                case Keyboard::Right: player.move(1, 0, mazeGenerator); break;
                }
            }
        }
        else if (event.type == Event::KeyReleased) {
            //cout << "Key Released: " << event.key.code << endl;
            if (event.key.code == Keyboard::I) {
                toggleReady = true; // Re-enable toggling once the key is released
            }
        }
    }

    void toggleInventory() {
        isGamePaused = !isGamePaused; // Toggle the game's paused state
        inventory.toggleVisibility(); // Toggle inventory visibility
        cout << "Toggle Inventory: Paused=" << isGamePaused << ", Visible=" << inventory.getIsVisible() << endl;
    }

    void run() {
        while (window.isOpen()) {
            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::Closed) {
                    window.close();
                }

                // Debug: Log all key events regardless of game state
                /*if (event.type == Event::KeyPressed || event.type == Event::KeyReleased) {
                    cout << "Event: " << (event.type == Event::KeyPressed ? "KeyPressed: " : "KeyReleased: ") << event.key.code << endl;
                }*/

                if (isMenuActive) {
                    handleMenuEvent(event);
                }
                else {
                    handleGameEvent(event); // Always handle game events to update toggleReady correctly
                    updateEnemies();
                }
            }

            window.clear();
            if (isMenuActive || menu.isInstructionsActive()) {
                menu.draw(window);
            }
            else {
                processCollisions();
                drawGame();
            }
            window.display();
        }
    }

    void drawGame() {
        if (!isGamePaused) {
            player.checkForItemPickup(mazeGenerator.getItems(), mazeGenerator.getItemCount());
            player.checkForTreasurePickup(mazeGenerator.getTreasures(), mazeGenerator.getTreasureCount());  // Assuming you have a method to access treasures

            currentProgress = calculateProgress(); // Update progress
            drawBars(window, currentProgress); // Draw updated progress bar

            mazeGenerator.draw(window);
            player.draw(window);
            for (int i = 0; i < MAX_ENEMIES; ++i) {
                if (enemies[i].isAlive()) {
                    enemies[i].draw(window);
                }
            }

            // Draw enemy health bars
            drawEnemyHealthBars(window);
        }
        else {
            // If the game is paused, draw the inventory or pause screen
            if (inventory.getIsVisible()) {
                inventory.draw(window);
            }
        }
    }

private:
    void handlePlayerInput(int keyCode) {
        // Handle different key inputs
        if (keyCode == Keyboard::I) {
            isGamePaused = !isGamePaused; // Toggle pause state
            inventory.toggleVisibility(); // Manage inventory visibility
        }
        else if (!isGamePaused) {
            int dx = 0, dy = 0;
            switch (keyCode) {
            case Keyboard::Up: dy = -1; break;
            case Keyboard::Down: dy = 1; break;
            case Keyboard::Left: dx = -1; break;
            case Keyboard::Right: dx = 1; break;
            default: break;
            }
            player.move(dx, dy, mazeGenerator); // Move player based on input
        }
    }
};

#endif