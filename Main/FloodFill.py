import collections

# --- Maze Configuration ---
MAZE_WIDTH = 16
MAZE_HEIGHT = 16

# --- Helper Functions & Classes ---

class Cell:
    """Represents a single cell in the maze, tracking its walls."""
    def __init__(self):
        # By default, a cell has walls on all four sides.
        # This is the standard assumption before exploration begins.
        self.north_wall = True
        self.east_wall = True
        self.south_wall = True
        self.west_wall = True

def initialize_maze(width, height):
    """Creates a grid of cells, representing the maze with all walls up."""
    return [[Cell() for _ in range(width)] for _ in range(height)]

def print_distance_grid(grid):
    """Prints the distance grid in a readable format."""
    print("--- Floodfill Distance Grid ---")
    for row in grid:
        # Format each cell to be 3 characters wide for alignment
        print(" | ".join(f"{cell:3}" for cell in row))
    print("---------------------------------------------------------------------------\n")

def print_maze_with_distances(maze, distances):
    """Prints a visual representation of the maze and the calculated distances."""
    print("--- Maze with Distances ---")
    for y in range(len(maze)):
        # Print north walls
        for x in range(len(maze[0])):
            print("+---" if maze[y][x].north_wall else "+   ", end="")
        print("+")

        # Print west walls and cell values
        for x in range(len(maze[0])):
            wall = "| " if maze[y][x].west_wall else "  "
            # Use -1 for unreachables, otherwise print the distance
            val = distances[y][x] if distances[y][x] != -1 else " X "
            print(f"{wall}{val:^3}", end="")
        print("|") # Print final east wall of the row

    # Print the bottom walls of the last row
    for x in range(len(maze[0])):
        print("+---", end="")
    print("+")
    print("---------------------------------------------------------------------------\n")


# --- Floodfill Algorithm Implementation ---

def floodfill(maze, goal_cells):
    """
    Calculates the shortest distance from every cell to the nearest goal cell
    using the Floodfill algorithm.

    Args:
        maze (list of list of Cell): The maze structure with wall data.
        goal_cells (list of tuples): A list of (x, y) coordinates for the goal cells.

    Returns:
        list of list of int: A grid where each cell's value is the shortest
                             distance to the goal. Unreachable cells are -1.
    """
    width = len(maze[0])
    height = len(maze)

    # Step 1: Set all cells to a "blank state" (-1 signifies unvisited).
    distances = [[-1 for _ in range(width)] for _ in range(height)]

    # A queue to hold cells that need to be processed.
    queue = collections.deque()

    # Step 2: Set all goal cells' values to 0 and add them to the queue.
    for goal_x, goal_y in goal_cells:
        if 0 <= goal_x < width and 0 <= goal_y < height:
            if distances[goal_y][goal_x] == -1: # Process only if not already a goal
                distances[goal_y][goal_x] = 0
                queue.append((goal_x, goal_y))
        else:
            print(f"Warning: Goal ({goal_x}, {goal_y}) is outside maze boundaries.")

    if not queue:
        print("Error: No valid goal cells provided.")
        return None

    # Step 3: While the queue is not empty...
    while queue:
        # a. Take the front cell from the queue.
        current_x, current_y = queue.popleft()
        current_distance = distances[current_y][current_x]
        current_cell = maze[current_y][current_x]

        # b. Check all accessible neighbors.
        # (dx, dy, attribute_name_on_current_cell)
        neighbors = [
            (0, -1, 'north_wall'), # North
            (1, 0, 'east_wall'),   # East
            (0, 1, 'south_wall'), # South
            (-1, 0, 'west_wall')   # West
        ]

        for dx, dy, wall_attr in neighbors:
            next_x, next_y = current_x + dx, current_y + dy

            # Check if the neighbor is within the maze boundaries.
            if 0 <= next_x < width and 0 <= next_y < height:
                # Check if there is no wall blocking the way from the current cell
                # AND if the neighbor cell is unvisited ("blank").
                if not getattr(current_cell, wall_attr) and distances[next_y][next_x] == -1:
                    # Set the neighbor's value to the current cell's value + 1.
                    distances[next_y][next_x] = current_distance + 1
                    # c. Add the newly processed neighbor to the queue.
                    queue.append((next_x, next_y))
        # d. If a neighbor is not accessible or not blank, we do nothing and the loop continues.

    return distances

# --- Main Execution ---
if __name__ == "__main__":
    # 1. Create the maze structure
    maze = initialize_maze(MAZE_WIDTH, MAZE_HEIGHT)

    # 2. Define the maze by "knocking down" walls.
    #    This is where you would input your known maze layout.
    #    For this example, we'll just open up a few paths to show it works.
    for y in range(MAZE_HEIGHT):
        for x in range(MAZE_WIDTH - 1):
            maze[y][x].east_wall = False
            maze[y][x+1].west_wall = False
    for y in range(MAZE_HEIGHT - 1):
        for x in range(MAZE_WIDTH):
            maze[y][x].south_wall = False
            maze[y+1][x].north_wall = False


    # 3. Set the goal cells for the floodfill (center 4 cells in a 16x16 maze)d
    GOAL_CELLS = [(7, 7), (8, 7), (7, 8), (8, 8)]

    # 4. Run the algorithm
    distance_grid = floodfill(maze, GOAL_CELLS)

    # 5. Print the results
    if distance_grid:
        # print_distance_grid(distance_grid) # Optional: print just the numbers
        print_maze_with_distances(maze, distance_grid)

