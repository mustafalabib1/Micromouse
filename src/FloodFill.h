#pragma once

#include "Maze.h"
#include "StepEnum.h"
#include <queue>
#include <vector>
#include <climits>

class FloodFill {
public:
    enStep getNextStep(const Maze& maze, int x, int y) {
        const Cell* currentCell = maze.getCell(x, y);
        if (!currentCell) {
            throw std::out_of_range("Current cell is out of maze bounds");
        }

        unsigned int currentDistance = currentCell->ManhattenDistance;
        std::vector<std::pair<enStep, std::pair<int, int>>> directions = {
            {enStep::Forward, {x, y - 1}},  // North
            {enStep::Right, {x + 1, y}},    // East
            {enStep::Backward, {x, y + 1}}, // South
            {enStep::Left, {x - 1, y}}      // West
        };

        for (const auto& dir : directions) {
            enStep step = dir.first;
            int newX = dir.second.first;
            int newY = dir.second.second;

            // Check if the move is valid (within bounds and no wall)
            if (newX >= 0 && newX < maze.getWidth() && newY >= 0 && newY < maze.getHeight()) {
                const Cell* neighbor = maze.getCell(newX, newY);
                if (neighbor && neighbor->ManhattenDistance < currentDistance) {
                    // Check for walls
                    if ((step == enStep::Forward && ((currentCell->walls & enWalls::Top) == enWalls::None)) ||
                        (step == enStep::Right && ((currentCell->walls & enWalls::Right) == enWalls::None)) ||
                        (step == enStep::Backward && ((currentCell->walls & enWalls::Bottom) == enWalls::None)) ||
                        (step == enStep::Left && ((currentCell->walls & enWalls::Left) == enWalls::None))) {
                        return step;
                    }
                }
            }
        }
    }
    void solve(Maze& maze) {
        // 1. Initialize all cell distances to max value
        for (int y = 0; y < maze.getHeight(); ++y) {
            for (int x = 0; x < maze.getWidth(); ++x) {
                maze.getCell(x, y)->ManhattenDistance = UINT_MAX;
            }
        }

        std::queue<std::pair<int, int>> q;

        // 2. Set goal cells distance to 0 and add them to the queue
        const auto& goalCells = maze.getGoalCells();
        for (const auto& goal : goalCells) {
            int x = goal.first;
            int y = goal.second;
            Cell* cell = maze.getCell(x, y);
            if (cell && cell->ManhattenDistance == UINT_MAX) {
                cell->ManhattenDistance = 0;
                q.push({x, y});
            }
        }

        // 3. Process the queue
        while (!q.empty()) {
            std::pair<int, int> currentCoords = q.front();
            q.pop();
            int x = currentCoords.first;
            int y = currentCoords.second;
            Cell* currentCell = maze.getCell(x, y);
            unsigned int currentDistance = currentCell->ManhattenDistance;

            // Check neighbors
            // North
            if (y > 0 && !maze.hasWall(x, y, enWalls::Top)) {
                Cell* neighbor = maze.getCell(x, y - 1);
                if (neighbor && neighbor->ManhattenDistance == UINT_MAX) {
                    neighbor->ManhattenDistance = currentDistance + 1;
                    q.push({x, y - 1});
                }
            }
            // East
            if (x < maze.getWidth() - 1 && !maze.hasWall(x, y, enWalls::Right)) {
                Cell* neighbor = maze.getCell(x + 1, y);
                if (neighbor && neighbor->ManhattenDistance == UINT_MAX) {
                    neighbor->ManhattenDistance = currentDistance + 1;
                    q.push({x + 1, y});
                }
            }
            // South
            if (y < maze.getHeight() - 1 && !maze.hasWall(x, y, enWalls::Bottom)) {
                Cell* neighbor = maze.getCell(x, y + 1);
                if (neighbor && neighbor->ManhattenDistance == UINT_MAX) {
                    neighbor->ManhattenDistance = currentDistance + 1;
                    q.push({x, y + 1});
                }
            }
            // West
            if (x > 0 && !maze.hasWall(x, y, enWalls::Left)) {
                Cell* neighbor = maze.getCell(x - 1, y);
                if (neighbor && neighbor->ManhattenDistance == UINT_MAX) {
                    neighbor->ManhattenDistance = currentDistance + 1;
                    q.push({x - 1, y});
                }
            }
        }
    }
};