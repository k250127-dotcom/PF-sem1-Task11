#include <stdio.h>

#define SIZE 5

struct Position {
    int row;
    int col;
};

int maze[SIZE][SIZE] = {
    {0, 1, 0, 0, 0},
    {0, 1, 0, 1, 0},
    {0, 0, 0, 1, 0},
    {0, 1, 1, 1, 0},
    {0, 0, 0, 0, 0}
};

struct Position path[SIZE * SIZE];
int pathLength = 0;

int solveMaze(int row, int col) {
    if (row < 0 || col < 0 || row >= SIZE || col >= SIZE || maze[row][col] != 0) {
        return 0;
    }
    
    maze[row][col] = 2;
    path[pathLength].row = row;
    path[pathLength].col = col;
    pathLength++;
    
    if (row == SIZE-1 && col == SIZE-1) {
        return 1;
    }
    
    if (solveMaze(row+1, col) || solveMaze(row, col+1) || 
        solveMaze(row-1, col) || solveMaze(row, col-1)) {
        return 1;
    }
    
    pathLength--;
    maze[row][col] = 0;
    return 0;
}

int main() {
    if (solveMaze(0, 0)) {
        printf("Path found! Coordinates:\n");
        for (int i = 0; i < pathLength; i++) {
            printf("(%d, %d)\n", path[i].row, path[i].col);
        }
    } else {
        printf("No path found!\n");
    }
    return 0;
}