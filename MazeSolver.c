#include <stdio.h>
#include <stdbool.h>

#define SIZE 6

// Maze: 0=path, 1=wall, 2=start, 3=end
int maze[SIZE][SIZE] = {
    {2, 0, 1, 1, 1, 1},
    {1, 0, 0, 0, 1, 1},
    {1, 1, 1, 0, 1, 1},
    {1, 1, 1, 0, 0, 1},
    {1, 1, 1, 1, 0, 1},
    {1, 1, 1, 1, 0, 3}
};

// To mark visited cells and solution path
bool visited[SIZE][SIZE];
int solution[SIZE][SIZE];

// Function to display the maze
void displayMaze() {
    printf("\nCurrent Maze:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (maze[i][j] == 0) printf(". ");      // Path
            else if (maze[i][j] == 1) printf("# "); // Wall
            else if (maze[i][j] == 2) printf("S "); // Start
            else if (maze[i][j] == 3) printf("E "); // End
        }
        printf("\n");
    }
}

// Function to display the solution
void displaySolution() {
    printf("\nSolution Path (X marks the path):\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (solution[i][j] == 1) printf("X ");  // Solution path
            else if (maze[i][j] == 0) printf(". "); // Path
            else if (maze[i][j] == 1) printf("# "); // Wall
            else if (maze[i][j] == 2) printf("S "); // Start
            else if (maze[i][j] == 3) printf("E "); // End
        }
        printf("\n");
    }
}

// Find start position
void findStart(int *startRow, int *startCol) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (maze[i][j] == 2) {
                *startRow = i;
                *startCol = j;
                return;
            }
        }
    }
}

// Check if move is valid
bool isValidMove(int row, int col) {
    // Check boundaries
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE)
        return false;
    
    // Check if it's a wall or already visited
    if (maze[row][col] == 1 || visited[row][col])
        return false;
    
    return true;
}

// Recursive pathfinding function (Depth-First Search)
bool findPath(int row, int col) {
    // If we reached the end
    if (maze[row][col] == 3) {
        solution[row][col] = 1; // Mark as part of solution
        return true;
    }
    
    // Mark current cell as visited
    visited[row][col] = true;
    
    // Try all four directions: Right, Down, Left, Up
    int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    
    for (int i = 0; i < 4; i++) {
        int newRow = row + directions[i][0];
        int newCol = col + directions[i][1];
        
        if (isValidMove(newRow, newCol)) {
            if (findPath(newRow, newCol)) {
                // If path found, mark current cell as part of solution
                solution[row][col] = 1;
                return true;
            }
        }
    }
    
    // No path found from this cell
    return false;
}

// Initialize arrays
void initialize() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            visited[i][j] = false;
            solution[i][j] = 0;
        }
    }
}

// Simple maze solver
void solveMaze() {
    int startRow, startCol;
    
    // Find start position
    findStart(&startRow, &startCol);
    
    printf("Starting maze solver...\n");
    printf("Start position: (%d, %d)\n", startRow, startCol);
    
    // Try to find path
    if (findPath(startRow, startCol)) {
        printf("\nPath found! Maze solved!\n");
        displaySolution();
    } else {
        printf("\n No path exists from start to end!\n");
    }
}

int main() {
    printf("=== MAZE SOLVER USING PATHFINDING ALGORITHM ===\n");
    
    // Display the original maze
    displayMaze();
    
    // Initialize visited and solution arrays
    initialize();
    
    // Solve the maze
    solveMaze();
    
    return 0;
}