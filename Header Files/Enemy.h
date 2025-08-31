#ifndef ENEMY_H
#define ENEMY_H

// Ibrahim Azhar 22i-0928
// Usman Haroon 22i-1177
// Muhammad Abbas 22i-1409
// Data Structures Project

#include <SFML/Graphics.hpp>
#include "MazeGenerator.h"

using namespace sf;

class Enemy {
private:
    Vector2i position;
    int health;
    RectangleShape shape;
    Clock damageClock;

public:
    bool isVisible;  // Visibility flag

    Enemy() : position(0, 0), health(50), isVisible(true) {
        shape.setSize(Vector2f(18.0f, 18.0f));
        shape.setFillColor(Color::Blue);
    }

    void setPosition(int x, int y) {
        position.x = x;
        position.y = y;
        updatePosition();
    }

    RectangleShape& getShape() {
        return shape;
    }

    int getHealth() const {
        return health;
    }

    void updatePosition() {
        shape.setPosition(position.x * 20.0f, position.y * 20.0f);
    }

    void move(MazeGenerator& maze) {
        // Random movement logic here
        // Ensure the movement doesn't happen if not visible
        if (!isVisible) return;

        int direction = rand() % 4;
        int dx = 0, dy = 0;
        switch (direction) {
        case 0: dy = -1; break;
        case 1: dy = 1; break;
        case 2: dx = -1; break;
        case 3: dx = 1; break;
        }
        Vector2i newPos = Vector2i(position.x + dx, position.y + dy);
        if (newPos.x >= 0 && newPos.x < maze.getWidth() && newPos.y >= 0 && newPos.y < maze.getHeight() && !maze.isWall(newPos.x, newPos.y)) {
            position = newPos;
            updatePosition();
        }
    }

    void draw(RenderWindow& window) {
        if (isVisible) {
            window.draw(shape);
        }
    }

    Vector2i getPosition() const {
        return position;
    }

    void receiveDamage(int damage) {
        if (damageClock.getElapsedTime().asSeconds() > 1.0) {
            health -= damage;
            damageClock.restart();
            if (health <= 0) {
                isVisible = false;  // Enemy becomes invisible when health is depleted
            }
        }
    }

    bool isAlive() const {
        return health > 0 && isVisible;
    }
};

#endif // ENEMY_H