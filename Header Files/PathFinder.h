#ifndef PATHFINDER_H
#define PATHFINDER_H

// Ibrahim Azhar 22i-0928
// Usman Haroon 22i-1177
// Muhammad Abbas 22i-1409
// Data Structures Project

#include <SFML/Graphics.hpp>
using namespace sf;

class Pathfinder {
public:
    static const int MAX_SIZE = 100;

    int findPath(int** maze, int width, int height, Vector2i start, Vector2i end) {
        int** distance = new int* [height];
        bool** visited = new bool* [height];

        for (int i = 0; i < height; ++i) {
            distance[i] = new int[width];
            visited[i] = new bool[width];
            for (int j = 0; j < width; ++j) {
                distance[i][j] = INT_MAX;
                visited[i][j] = false;
            }
        }

        distance[start.y][start.x] = 0;

        for (int i = 0; i < height * width; ++i) {
            int minDist = INT_MAX;
            int minY = -1, minX = -1;

            for (int y = 0; y < height; ++y) {
                for (int x = 0; x < width; ++x) {
                    if (!visited[y][x] && distance[y][x] < minDist) {
                        minDist = distance[y][x];
                        minY = y;
                        minX = x;
                    }
                }
            }

            visited[minY][minX] = true;
            if (minY == end.y && minX == end.x) {
                break;
            }

            for (int dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    if (dx == 0 && dy == 0) continue; // Skip the current node
                    if (dx != 0 && dy != 0) continue; // Ignore diagonal neighbours

                    int newY = minY + dy;
                    int newX = minX + dx;

                    if (newY >= 0 && newY < height && newX >= 0 && newX < width) {
                        if (!visited[newY][newX] && maze[newY][newX] == 0) {
                            int newDist = distance[minY][minX] + 1;
                            if (newDist < distance[newY][newX]) {
                                distance[newY][newX] = newDist;
                            }
                        }
                    }
                }
            }
        }

        int pathLength = distance[end.y][end.x] == INT_MAX ? -1 : distance[end.y][end.x];

        for (int i = 0; i < height; ++i) {
            delete[] distance[i];
            delete[] visited[i];
        }
        delete[] distance;
        delete[] visited;

        return pathLength;
    }

};

#endif