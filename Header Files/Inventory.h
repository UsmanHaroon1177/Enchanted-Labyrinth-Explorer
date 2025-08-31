#ifndef INVENTORY_H
#define INVENTORY_H

// Ibrahim Azhar 22i-0928
// Usman Haroon 22i-1177
// Muhammad Abbas 22i-1409
// Data Structures Project

#include <SFML/Graphics.hpp>
#include "Item.h"
#include "Treasure.h"
#include "AVLTree.h"
using namespace sf;
using namespace std;

class Inventory {
private:
    AVLTree<Item> items;
    AVLTree<Treasure> treasures; // New AVLTree for treasures
    bool isVisible;
    Font font;
    Text text;
    int itemsPerRow;

public:
    Inventory() : isVisible(false), itemsPerRow(4) {
        font.loadFromFile("sansation.ttf");
        text.setFont(font);
        text.setCharacterSize(24);
        text.setFillColor(Color::White);
    }

    void addItem(const Item& item) {
        items.insert(item);
    }

    void addTreasure(const Treasure& treasure) {
        treasures.insert(treasure);
        cout << "Treasure added to inventory with value: " << treasure.value << endl;
    }

    void toggleVisibility() {
        isVisible = !isVisible;
    }

    bool getIsVisible() const {
        return isVisible;
    }

    void draw(RenderWindow& window) {
        if (!isVisible) return;

        RectangleShape background(Vector2f(window.getSize().x, window.getSize().y));
        background.setFillColor(Color(0, 0, 0, 150));
        window.draw(background);

        text.setString("Inventory:");
        text.setPosition(10, 10);
        window.draw(text);

        Vector2f startPosition(window.getSize().x / 2, 50);
        if (items.getRoot() != nullptr) {
            drawAVLTreeItems(window, items.getRoot(), startPosition, 200, 1);
        }

        Vector2f treasureStartPosition(window.getSize().x / 2, 250);
        if (treasures.getRoot() != nullptr) {
            drawAVLTreeTreasures(window, treasures.getRoot(), treasureStartPosition, 200, 1);
        }
    }

private:
    void drawAVLTreeTreasures(RenderWindow& window, AVLNode<Treasure>* node, Vector2f position, float horizontalSpacing, int depth) {
        if (node == nullptr) return;

        CircleShape circle(20);
        circle.setPosition(position - Vector2f(20, 20));
        circle.setFillColor(Color::Yellow);
        window.draw(circle);

        Text valueText;
        valueText.setFont(font);
        valueText.setCharacterSize(18);
        valueText.setFillColor(Color::White);
        valueText.setString(to_string(node->value.value));
        valueText.setPosition(position.x + 25, position.y - 10);
        window.draw(valueText);

        float verticalSpacing = 60;
        Vector2f leftPosition = position - Vector2f(horizontalSpacing / 2, 0);
        Vector2f rightPosition = position + Vector2f(horizontalSpacing / 2, 0);

        if (depth < 4) { // Limit depth to prevent overlap
            if (node->left != nullptr) {
                Vertex line[] = {
                    Vertex(position + Vector2f(0, 20), Color::Red),
                    Vertex(leftPosition + Vector2f(0, verticalSpacing - 20), Color::Red)
                };
                window.draw(line, 2, Lines);
                drawAVLTreeTreasures(window, node->left, leftPosition + Vector2f(0, verticalSpacing), horizontalSpacing / 2, depth + 1);
            }
            if (node->right != nullptr) {
                Vertex line[] = {
                    Vertex(position + Vector2f(0, 20), Color::Red),
                    Vertex(rightPosition + Vector2f(0, verticalSpacing - 20), Color::Red)
                };
                window.draw(line, 2, Lines);
                drawAVLTreeTreasures(window, node->right, rightPosition + Vector2f(0, verticalSpacing), horizontalSpacing / 2, depth + 1);
            }
        }
    }

    void drawAVLTreeItems(RenderWindow& window, AVLNode<Item>* node, Vector2f position, float horizontalSpacing, int depth) {
        if (node == nullptr) return;

        // Drawing the node as a circle
        CircleShape circle(20);
        circle.setPosition(position - Vector2f(20, 20)); // Center the circle on the node's position
        circle.setFillColor(Color::White);
        window.draw(circle);

        // Display the item type name next to the node
        Text itemText;
        itemText.setFont(font);
        itemText.setCharacterSize(18);
        itemText.setFillColor(Color::White);
        itemText.setString(getItemName(node->value.type)); // Function to get item type name
        itemText.setPosition(position.x + 25, position.y - 10);
        window.draw(itemText);

        // Calculate positions for the children nodes
        float verticalSpacing = 60; // Vertical spacing between levels of the tree
        Vector2f leftPosition = position - Vector2f(horizontalSpacing / 2, 0); // Position for the left child
        Vector2f rightPosition = position + Vector2f(horizontalSpacing / 2, 0); // Position for the right child

        // Limit the tree depth to prevent overlap in the drawing
        if (depth < 4) {
            // Draw lines to children nodes if they exist
            if (node->left != nullptr) {
                Vertex line[] = {
                    Vertex(position + Vector2f(0, 20), Color::Red), // Start at the bottom center of the current node
                    Vertex(leftPosition + Vector2f(0, verticalSpacing - 20), Color::Red) // End just above the next node
                };
                window.draw(line, 2, Lines);
                drawAVLTreeItems(window, node->left, leftPosition + Vector2f(0, verticalSpacing), horizontalSpacing / 2, depth + 1);
            }
            if (node->right != nullptr) {
                Vertex line[] = {
                    Vertex(position + Vector2f(0, 20), Color::Red),
                    Vertex(rightPosition + Vector2f(0, verticalSpacing - 20), Color::Red)
                };
                window.draw(line, 2, Lines);
                drawAVLTreeItems(window, node->right, rightPosition + Vector2f(0, verticalSpacing), horizontalSpacing / 2, depth + 1);
            }
        }
    }


    string getItemName(ItemType type) {
        switch (type) {
        case WallJump: return "WallJump";
        case Sword: return "Sword";
        default: return "Unknown";
        }
    }

    // Helper to access private root in AVLTree
    friend class AVLTree<Item>;
};

#endif // INVENTORY_H
