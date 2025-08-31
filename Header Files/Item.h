#ifndef ITEM_H
#define ITEM_H

// Ibrahim Azhar 22i-0928
// Usman Haroon 22i-1177
// Muhammad Abbas 22i-1409
// Data Structures Project

#include <SFML/Graphics.hpp>
using namespace sf;

enum ItemType {
    None,
    WallJump,
    Sword
};

struct Item {
    ItemType type;
    RectangleShape shape;
    bool isPickedUp;

    Item() : type(None), isPickedUp(false) {
        shape.setSize(Vector2f(9.0f, 9.0f)); // Half the size of the player
        shape.setFillColor(Color::Transparent); // Default color
    }

    void setType(ItemType itemType, Vector2f position) {
        type = itemType;
        shape.setPosition(position);
        switch (type) {
        case WallJump:
            shape.setFillColor(Color::Blue);
            break;
        case Sword:
            shape.setFillColor(Color::Yellow);
            break;
        default:
            shape.setFillColor(Color::Transparent);
            break;
        }
    }

    void draw(RenderWindow& window) {
        if (!isPickedUp) {
            window.draw(shape);
        }
    }

    // Comparison operators for AVL Tree sorting
    bool operator<(const Item& other) const {
        return this->type < other.type;
    }

    bool operator>(const Item& other) const {
        return this->type > other.type;
    }
};

#endif
