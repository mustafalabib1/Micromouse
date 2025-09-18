#include <Ulrasonic.h>
struct Cell
{
    unsigned int ManhattenDistance = 0;
    enWalls walls = enWalls::None;
    Cell(unsigned int ManhattenDistance, enWalls walls) : ManhattenDistance(ManhattenDistance), walls(walls){}
};
