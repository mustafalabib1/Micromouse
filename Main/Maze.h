#pragma once

#include "Cell.h"
#include <vector>
#include <utility> // For std::pair

class Maze
{
public:
    Maze(int width, int height) : width(width), height(height)
    {
        cells.assign(height, std::vector<Cell>(width, Cell(0, enWalls::None)));

        // For other sizes, use the center cells
        int centerX1 = width / 2 - 1;
        int centerY1 = height / 2 - 1;
        int centerX2 = width / 2;
        int centerY2 = height / 2;
        goalCells.push_back({centerX1, centerY1});
        goalCells.push_back({centerX2, centerY1});
        goalCells.push_back({centerX1, centerY2});
        goalCells.push_back({centerX2, centerY2});
    }

    Cell *getCell(int x, int y)
    {
        if (x >= 0 && x < width && y >= 0 && y < height)
        {
            return &cells[y][x];
        }
        return nullptr;
    }

    const Cell *getCell(int x, int y) const
    {
        if (x >= 0 && x < width && y >= 0 && y < height)
        {
            return &cells[y][x];
        }
        return nullptr;
    }

    int getWidth() const
    {
        return width;
    }

    int getHeight() const
    {
        return height;
    }

    const std::vector<std::pair<int, int>> &getGoalCells() const
    {
        return goalCells;
    }

    void setWall(int x, int y, enWalls wall)
    {
        Cell *cell = getCell(x, y);
        if (cell)
        {
            cell->walls |= wall;
        }
    }

    void removeWall(int x, int y, enWalls wall)
    {
        Cell *cell = getCell(x, y);
        if (cell)
        {
            cell->walls = cell->walls & ~wall;
        }
    }

    bool hasWall(int x, int y, enWalls wall) const
    {
        const Cell *cell = getCell(x, y);
        if (cell)
        {
            return (cell->walls & wall) != enWalls::None;
        }
        return true; // Treat out of bounds as a wall
    }

    std::vector<Cell *> getNeighbors(int x, int y)
    {
        std::vector<Cell *> neighbors;

        // North
        if (y > 0 && !hasWall(x, y, enWalls::Top))
        {
            neighbors.push_back(getCell(x, y - 1));
        }
        // East
        if (x < width - 1 && !hasWall(x, y, enWalls::Right))
        {
            neighbors.push_back(getCell(x + 1, y));
        }
        // South
        if (y < height - 1 && !hasWall(x, y, enWalls::Bottom))
        {
            neighbors.push_back(getCell(x, y + 1));
        }
        // West
        if (x > 0 && !hasWall(x, y, enWalls::Left))
        {
            neighbors.push_back(getCell(x - 1, y));
        }
        return neighbors;
    }
    

private:
    int width;
    int height;
    std::vector<std::vector<Cell>> cells;
    std::vector<std::pair<int, int>> goalCells;
};