#ifndef MENU_H
#define MENU_H

// Ibrahim Azhar 22i-0928
// Usman Haroon 22i-1177
// Muhammad Abbas 22i-1409
// Data Structures Project

#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
using namespace sf;
using namespace std;

class Menu {
private:
    Text options[2];
    Font font;
    Sprite background;
    Texture backgroundTexture;
    int currentSelection;
    bool isShowingInstructions;
    RenderWindow& window; // Reference to the game window

public:
    Menu(RenderWindow& win) : window(win), currentSelection(0), isShowingInstructions(false) {
        if (!font.loadFromFile("sansation.ttf")) {
            cout << "Error loading font!" << endl;
        }
        if (!backgroundTexture.loadFromFile("menu_background.jpg")) {
            cout << "Error loading menu background image!" << endl;
        }
        else {
            background.setTexture(backgroundTexture);

            // Adjust background scale to fit the window
            float scaleX = window.getSize().x / static_cast<float>(backgroundTexture.getSize().x);
            float scaleY = window.getSize().y / static_cast<float>(backgroundTexture.getSize().y);
            background.setScale(scaleX, scaleY);
        }

        string optionNames[2] = { "Play", "Instructions" };
        for (int i = 0; i < 2; ++i) {
            options[i].setFont(font);
            options[i].setString(optionNames[i]);
            options[i].setCharacterSize(30);
            options[i].setFillColor(Color::Black);  // Initial color set to black
            // Center the options horizontally and space them out vertically
            FloatRect textRect = options[i].getLocalBounds();
            options[i].setOrigin(textRect.width / 2, textRect.height / 2);
            options[i].setPosition(window.getSize().x / 2, window.getSize().y / 2 + i * 50);
        }
        // Highlight the first option by default
        options[0].setFillColor(Color::Red);
    }

    void draw(RenderWindow& window) {
        window.draw(background);
        for (auto& option : options) {
            window.draw(option);
        }
        if (isShowingInstructions) {
            drawInstructions(window);
        }
    }

    void moveUp() {
        if (currentSelection > 0) {
            options[currentSelection].setFillColor(Color::Black);
            currentSelection--;
            options[currentSelection].setFillColor(Color::Red);
        }
    }

    void moveDown() {
        if (currentSelection < 1) {
            options[currentSelection].setFillColor(Color::Black);
            currentSelection++;
            options[currentSelection].setFillColor(Color::Red);
        }
    }

    void drawInstructions(RenderWindow& window) {
        Text instructions;
        instructions.setFont(font);
        instructions.setString("Use arrow keys to navigate the maze.\nPress 'I' to toggle inventory.\nPress 'ESC' to return to the menu.");
        instructions.setCharacterSize(24);
        instructions.setFillColor(Color::White);
        instructions.setPosition(50, 50); // Adjust the position as necessary

        window.draw(instructions);
    }

    int getSelectedOption() const {
        return currentSelection;
    }

    void activateInstructions() {
        isShowingInstructions = true;
    }

    void deactivateInstructions() {
        isShowingInstructions = false;
    }

    bool isInstructionsActive() const {
        return isShowingInstructions;
    }
};

#endif