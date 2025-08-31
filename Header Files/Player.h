#ifndef PLAYER_H
#define PLAYER_H

// Ibrahim Azhar 22i-0928
// Usman Haroon 22i-1177
// Muhammad Abbas 22i-1409
// Data Structures Project

#include <SFML/Graphics.hpp>
#include "MazeGenerator.h"
#include "Inventory.h"
#include "Item.h"
#include "Treasure.h"
#include "Enemy.h"
using namespace sf;

class Player {
private:
    RectangleShape shape;
    float speedMultiplier;
    Clock damageClock;
    bool hasSword, hasBoost;
    Inventory& playerInventory;
    float x, y;
    int health;
    Clock boostTimer;

public:
    Player(Inventory& inv) : playerInventory(inv), speedMultiplier(1.0f),
        hasSword(false), hasBoost(false), x(1), y(1), health(100) {
        shape.setSize(Vector2f(18.0f, 18.0f));
        shape.setFillColor(Color::Red);
    }

    Vector2i getPosition() const {
        return Vector2i(static_cast<int>(x), static_cast<int>(y));
    }

    RectangleShape& getShape() {
        return shape;
    }

    int getHealth() const {
        return health;
    }

    void setPosition(Vector2f position) {
        x = position.x;
        y = position.y;
        updatePosition();
    }

    void move(int dx, int dy, MazeGenerator& maze) {
        // Check if speed boost is active and apply the multiplier
        float elapsed = boostTimer.getElapsedTime().asSeconds();
        if (hasBoost && elapsed > 7) {
            hasBoost = false;
            speedMultiplier = 1.0f;  // Reset to normal speed after 30 seconds
        }

        // Apply speed multiplier to movement
        int newX = static_cast<int>(x + dx * speedMultiplier);
        int newY = static_cast<int>(y + dy * speedMultiplier);

        if (!maze.isWall(newX, newY)) {
            x = newX;
            y = newY;
            updatePosition();
        }
    }

    void updatePosition() {
        shape.setPosition(x * 20.0f, y * 20.0f);
    }

    void draw(RenderWindow& window) {
        window.draw(shape);
        if (hasSword) {
            RectangleShape swordShape(Vector2f(10.0f, 2.0f));
            swordShape.setPosition(shape.getPosition().x + shape.getSize().x / 2, shape.getPosition().y + shape.getSize().y / 2);
            swordShape.setFillColor(Color::Yellow);
            window.draw(swordShape);
        }
    }

    void checkForItemPickup(Item* items, int itemCount) {
        for (int i = 0; i < itemCount; ++i) {
            if (!items[i].isPickedUp && shape.getGlobalBounds().intersects(items[i].shape.getGlobalBounds())) {
                pickUpItem(items[i]);
            }
        }
    }

    void pickUpItem(Item& item) {
        playerInventory.addItem(item);
        item.isPickedUp = true;
        if (item.type == ItemType::Sword) {
            hasSword = true;
        }
        else if (item.type == ItemType::WallJump) {
            hasBoost = true;
            speedMultiplier = 2.0f;  // Double the speed
            boostTimer.restart();    // Restart the timer when a new potion is picked up
        }
    }


    void receiveDamage(int damage) {
        if (damageClock.getElapsedTime().asMilliseconds() > 100) {  // Lower the threshold to 100 milliseconds
            health -= damage;
            cout << "Damage received: " << damage << ", New Health: " << health << endl;
            damageClock.restart();
        }
        else {
            cout << "Damage attempt blocked by clock. Time since last damage: " << damageClock.getElapsedTime().asMilliseconds() << "ms" << endl;
        }
    }

    bool isAlive() const {
        return health > 0;
    }

    void attack(Enemy& enemy) {
        if (damageClock.getElapsedTime().asSeconds() > 1.0) {
            int damage = hasSword ? 20 : 5;
            enemy.receiveDamage(damage);
            damageClock.restart();
        }
    }

    void collectTreasure(Treasure& treasure) {
        if (!treasure.isCollected) {
            treasure.isCollected = true;
            playerInventory.addTreasure(treasure); // Add collected treasure to the inventory
            cout << "Treasure collected with value: " << treasure.value << endl;
        }
    }

    void checkForTreasurePickup(Treasure* treasures, int treasureCount) {
        for (int i = 0; i < treasureCount; ++i) {
            if (!treasures[i].isCollected) {
                // Assuming each treasure is represented as a circle of radius 5, you should define its bounding box.
                FloatRect treasureBounds(treasures[i].position.x - 5, treasures[i].position.y - 5, 10, 10);
                if (shape.getGlobalBounds().intersects(treasureBounds)) {
                    collectTreasure(treasures[i]);
                }
            }
        }
    }


};

#endif // PLAYER_H