#ifndef MAZE_GENERATOR_H
#define MAZE_GENERATOR_H

// Ibrahim Azhar 22i-0928
// Usman Haroon 22i-1177
// Muhammad Abbas 22i-1409
// Data Structures Project

#include <SFML/Graphics.hpp>
#include "Stack.h"
#include "Item.h"
#include "Treasure.h"
#include <cstdlib>
#include <ctime>
using namespace std;
using namespace sf;

class MazeGenerator {
private:
    static const int MAX_TREASURES = 10;
    int width, height;
    int** maze;
    Item items[4]; // Fixed size for a total of 4 items
    Treasure treasures[MAX_TREASURES];
    int itemCount;
    int treasureCount;
    Vector2i endPoint;

    void allocateMaze() {
        maze = new int* [height];
        for (int i = 0; i < height; ++i) {
            maze[i] = new int[width];
            for (int j = 0; j < width; ++j) {
                maze[i][j] = 1; // Start with all walls
            }
        }
    }

public:
    MazeGenerator(int w, int h) : width(w), height(h), itemCount(0), treasureCount(0) {
        srand(time(nullptr));
        allocateMaze();
        generate();
        placeItems();
        placeTreasures();
    }

    ~MazeGenerator() {
        for (int i = 0; i < height; ++i) {
            delete[] maze[i];
        }
        delete[] maze;
    }

    int getWidth() {
        return width;
    }

    int getHeight() {
        return height;
    }

    void generate() {
        Stack stack;
        int x = 1;
        int y = 1;
        maze[y][x] = 0; // Start at a random point
        stack.push(Point(x, y));

        while (!stack.isEmpty()) {
            Point current = stack.pop();
            x = current.x;
            y = current.y;

            int dirs[4][2] = { {2, 0}, {-2, 0}, {0, 2}, {0, -2} };
            random_shuffle(&dirs[0], &dirs[4]); // Randomize directions

            for (int i = 0; i < 4; i++) {
                int dx = dirs[i][0], dy = dirs[i][1];
                int nx = x + dx, ny = y + dy;
                if (nx > 0 && ny > 0 && nx < width - 1 && ny < height - 1 && maze[ny][nx] == 1) {
                    if (maze[ny - dy / 2][nx - dx / 2] == 1) {
                        maze[ny][nx] = 0;
                        maze[ny - dy / 2][nx - dx / 2] = 0;
                        stack.push(Point(nx, ny));
                    }
                }
            }
        }
    }

    void addTreasure(const Treasure& treasure) {
        if (treasureCount < MAX_TREASURES) {
            treasures[treasureCount++] = treasure;
        }
    }

    void placeItems() {
        while (itemCount < 4) {
            int x = rand() % width;
            int y = rand() % height;
            if (maze[y][x] == 0 && !isItemPlaced(x, y)) {
                ItemType type = (itemCount < 2) ? WallJump : Sword; // First two items are boots, next two are swords
                items[itemCount].setType(type, Vector2f(x * 20.0f + 5.0f, y * 20.0f + 5.0f));
                itemCount++;
            }
        }
    }

    void placeTreasures() {
        cout << "Placing treasures..." << endl;
        Vector2f startPosition = getStartPosition(); // Ensure this method returns the correct start position as a Vector2f
        while (treasureCount < MAX_TREASURES) {
            int x = rand() % width;
            int y = rand() % height;
            Vector2f pos(x * 20.0f, y * 20.0f);
            float distance = sqrt(pow(pos.x - startPosition.x, 2) + pow(pos.y - startPosition.y, 2));

            if (maze[y][x] == 0 && !isTreasurePlaced(x, y) && distance > 40.0f) { // Ensure a minimum distance, e.g., 40 pixels
                int value = rand() % 10 + 1;
                treasures[treasureCount] = Treasure(value, pos);
                cout << "Treasure placed at: " << x << ", " << y << " with value " << value << endl;
                treasureCount++;
            }
        }
    }

    void draw(RenderWindow& window) {
        float cellSize = 20.0f;
        RectangleShape cell(Vector2f(cellSize - 1, cellSize - 1));
        for (int i = 0; i < height; ++i) {
            for (int j = 0; j < width; ++j) {
                cell.setPosition(j * cellSize, i * cellSize);
                cell.setFillColor(maze[i][j] == 1 ? Color::White : Color::Black);
                window.draw(cell);
            }
        }

        for (int i = 0; i < itemCount; ++i) {
            items[i].draw(window);
        }

        // Make sure this is called to draw treasures
        for (int i = 0; i < treasureCount; ++i) {
            treasures[i].draw(window);
        }
    }

    Treasure* getTreasures() {
        return treasures;
    }

    int getTreasureCount() const {
        return treasureCount;
    }

    bool isWall(int x, int y) {
        return maze[y][x] == 1;
    }

    bool isItemPlaced(int x, int y) {
        Vector2f position(x * 20.0f + 5.0f, y * 20.0f + 5.0f);
        for (int i = 0; i < itemCount; ++i) {
            if (items[i].shape.getPosition() == position) {
                return true;
            }
        }
        return false;
    }

    bool isTreasurePlaced(int x, int y) {
        Vector2f position(x * 20.0f, y * 20.0f);
        for (int i = 0; i < treasureCount; ++i) {
            if (treasures[i].position == position) {
                return true;
            }
        }
        return false;
    }

    Vector2f getStartPosition() {
        for (int i = 2; i < height - 2; ++i) {
            for (int j = 2; j < width - 2; ++j) {
                if (maze[i][j] == 0) { // Find the first empty space
                    return Vector2f(static_cast<float>(j), static_cast<float>(i));
                }
            }
        }
        return Vector2f(1.f, 1.f); // Default position if no empty space is found
    }

    Item* getItems() {
        return items;
    }

    int getItemCount() const {
        return itemCount;
    }

    void setEndPoint(Vector2i point) {
        // Check if the point is within the maze bounds before accessing the array
        if (point.x >= 0 && point.x < width && point.y >= 0 && point.y < height) {
            endPoint = point;
            // Ensure the endpoint is an open space
            maze[point.y][point.x] = 0;
        }
        else {
            // Handle the error, possibly set to a default value or throw an exception
            cout << "Error: Endpoint is out of bounds." << endl;
        }
    }

    Vector2i getEndPoint() const {
        return endPoint;
    }

    Vector2i findEndPoint(Vector2i start, int minDistanceFromStart = 5) {
        Vector2i endPoint;
        int maxDistance = -1;

        // Search for a point that is not a wall and is at least minDistanceFromStart away from the start
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                int distance = abs(x - start.x) + abs(y - start.y);
                if (maze[y][x] == 0 && distance > minDistanceFromStart && distance > maxDistance) {
                    endPoint = Vector2i(x, y);
                    maxDistance = distance;
                }
            }
        }

        // If no point was found, return an invalid point
        if (maxDistance == -1) {
            return Vector2i(-1, -1);
        }

        return endPoint;
    }

    int** getMazeData() const {
        return maze;
    }

    void printMaze(int** maze, int width, int height) {
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                cout << (maze[i][j] == 1 ? "█" : " ");
            }
            cout << endl;
        }
    }

};

#endif
