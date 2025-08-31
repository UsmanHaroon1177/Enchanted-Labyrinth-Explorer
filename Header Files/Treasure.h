#ifndef TREASURE_H
#define TREASURE_H

// Ibrahim Azhar 22i-0928
// Usman Haroon 22i-1177
// Muhammad Abbas 22i-1409
// Data Structures Project

#include <SFML/Graphics.hpp>
using namespace sf;

struct Treasure {
    int value;
    Vector2f position;
    bool isCollected;

    Treasure() : value(0), position(Vector2f(0, 0)), isCollected(false) {}

    Treasure(int val, Vector2f pos) : value(val), position(pos), isCollected(false) {}

    void draw(RenderWindow& window) {
        if (!isCollected) {
            CircleShape shape(5); // Small circle for visualization
            shape.setPosition(position);
            shape.setFillColor(Color::Yellow);
            window.draw(shape);
        }
    }

    // Comparison operators for AVL Tree sorting
    bool operator<(const Treasure& other) const {
        return this->value < other.value;
    }

    bool operator>(const Treasure& other) const {
        return this->value > other.value;
    }
};

#endif // TREASURE_H
