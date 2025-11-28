#include <stdio.h>

struct Move {
    int disk;
    char from;
    char to;
};

struct Move moves[1000];
int moveCount = 0;

void hanoi(int n, char from, char to, char aux) {
    if (n == 1) {
        moves[moveCount].disk = n;
        moves[moveCount].from = from;
        moves[moveCount].to = to;
        moveCount++;
        return;
    }
    
    hanoi(n-1, from, aux, to);
    
    moves[moveCount].disk = n;
    moves[moveCount].from = from;
    moves[moveCount].to = to;
    moveCount++;
    
    hanoi(n-1, aux, to, from);
}

int main() {
    int n = 3;
    
    hanoi(n, 'A', 'C', 'B');
    
    printf("Total moves: %d\n", moveCount);
    
    for (int i = 0; i < moveCount; i++) {
        printf("Move %d: Disk %d from %c to %c\n", 
               i+1, moves[i].disk, moves[i].from, moves[i].to);
    }
    
    return 0;
}