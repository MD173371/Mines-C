/*
FILE: gameboard.c
AUTHOR: Michael Durkan
PURPOSE: Functions for creation of gameboard and its usage
LASTMOD: 15/11/24 
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "constants.h"
#include "gameboard.h"
#include "linkedList.h"
#include "macros.h"
#include "random.h"

Square** makeGridArr(int rows, int cols) {
    Square** gameGrid;

    gameGrid = (Square**)malloc(sizeof(Square*) * rows);

    for (int i = 0; i < rows; i++) {
        gameGrid[i] = (Square*)malloc(sizeof(Square) * cols);
    }

    return gameGrid;
}

Square** initFillGrid(int rows, int cols, Square** gameGrid) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) { 
            gameGrid[i][j].isMine = FALSE;
            gameGrid[i][j].visited = FALSE;
            gameGrid[i][j].revealed = FALSE;
            gameGrid[i][j].adjMines = 0;
            gameGrid[i][j].rowIdx = i;
            gameGrid[i][j].colIdx = j;
            
        }
    }
    
    return gameGrid;
}

Square** placeMines(int rows, int cols, int numMines, Square** gameGrid) {
    int rowIdx, colIdx;

    for (int i = 0; i < numMines; i++) {
        do {
            rowIdx = randBetween(0, rows - 1);
            colIdx = randBetween(0, cols - 1);
            if (gameGrid[rowIdx][colIdx].adjMines == 0) {
                gameGrid[rowIdx][colIdx].isMine = TRUE;
                gameGrid[rowIdx][colIdx].adjMines = 9;
            }
            else if (gameGrid[rowIdx][colIdx].isMine == TRUE) {
                numMines++;
            }
        } while (gameGrid[rowIdx][colIdx].isMine != TRUE);        
    }

    return gameGrid;
}

Square** initAdjNumsTop(int rows, int cols, Square** gameGrid) {
    int numAdj = 0;
    for (int i = 0; i < cols; i++) {
        if (gameGrid[0][i].adjMines == 0) {
            if (i != 0) {
                if (gameGrid[1][i - 1].isMine == TRUE) {
                    numAdj++; 
                }
                if (gameGrid[0][i - 1].isMine == TRUE) {
                    numAdj++;
                }
            }
            if (gameGrid[1][i].isMine == TRUE) {
                numAdj++;
            }
            if (i != cols - 1) {
                if (gameGrid[1][i + 1].isMine == TRUE) {
                    numAdj++;
                }
                if (gameGrid[0][i + 1].isMine == TRUE) {
                    numAdj++;
                }
            }
            gameGrid[0][i].adjMines= numAdj;
        } 
        numAdj = 0;
    }

    return gameGrid;
}

Square** initAdjNumsBot(int rows, int cols, Square** gameGrid) {
    int numAdj = 0;
    for (int i = 0; i < cols; i++) {
        if (gameGrid[rows - 1][i].adjMines == 0) {
            if (i != 0) {
                if (gameGrid[rows - 2][i - 1].isMine == TRUE) {
                    numAdj++; 
                }
                if (gameGrid[rows - 1][i - 1].isMine == TRUE) {
                    numAdj++;
                }
            }
            if (gameGrid[rows - 2][i].isMine == TRUE) {
                numAdj++;
            }
            if (i != cols - 1) {
                if (gameGrid[rows - 2][i + 1].isMine == TRUE) {
                    numAdj++;
                }
                if (gameGrid[rows - 1][i + 1].isMine == TRUE) {
                    numAdj++;
                }
            }
            gameGrid[rows - 1][i].adjMines = numAdj;
        } 
        numAdj = 0;
    }

    return gameGrid;
}

Square** initAdjNumsLeft(int rows, int cols, Square** gameGrid) {
    int numAdj = 0;
    for (int i = 1; i < rows - 1; i++) {
        if (gameGrid[i][0].adjMines == 0) {
            if( gameGrid[i][1].isMine == TRUE) {
                numAdj++;
            }
            if (gameGrid[i - 1][1].isMine == TRUE) {
                numAdj++;
            }
            if (gameGrid[i + 1][1].isMine == TRUE) {
                numAdj++;
            }
            if (gameGrid[i + 1][0].isMine == TRUE) {
                numAdj++;
            }
            if (gameGrid[i - 1][0].isMine == TRUE) {
                numAdj++;
            }
            gameGrid[i][0].adjMines = numAdj;
        }
        numAdj = 0;
    }

    return gameGrid;
}

Square** initAdjNumsRight(int rows, int cols, Square** gameGrid) {
    int numAdj = 0;
    for (int i = 1; i < rows - 1; i++) {
        if (gameGrid[i][cols - 1].adjMines == 0) {
            if (gameGrid[i][cols -2].isMine == TRUE) {
                numAdj++;
            }
            if (gameGrid[i - 1][cols - 2].isMine == TRUE) {
                numAdj++;
            }
            if (gameGrid[i + 1][cols - 2].isMine == TRUE) {
                numAdj++;
            }
            if (gameGrid[i + 1][cols - 1].isMine == TRUE) {
                numAdj++;
            }
            if (gameGrid[i - 1][cols - 1].isMine == TRUE) {
                numAdj++;
            }
            gameGrid[i][cols - 1].adjMines = numAdj;
        }
        numAdj = 0;
    }

    return gameGrid;
}

Square** initAdjNumsMid(int rows, int cols, Square** gameGrid) {
    int numAdj = 0;
    for (int i = 1; i < rows - 1; i++) {
        for (int j = 1; j < cols - 1; j++) {
            if (gameGrid[i][j].adjMines == 0) {
                if (gameGrid[i - 1][j - 1].isMine == TRUE) {
                    numAdj++;
                }
                if (gameGrid[i - 1][j].isMine == TRUE) {
                    numAdj++;
                }
                if (gameGrid[i - 1][j + 1].isMine == TRUE) {
                    numAdj++;
                }
                if (gameGrid[i + 1][j - 1].isMine == TRUE) {
                    numAdj++;
                }
                if (gameGrid[i + 1][j].isMine == TRUE) {
                    numAdj++;
                }
                if (gameGrid[i + 1][j + 1].isMine == TRUE) {
                    numAdj++;
                }
                if (gameGrid[i][j - 1].isMine == TRUE) {
                    numAdj++;
                }
                if (gameGrid[i][j + 1].isMine == TRUE) {
                    numAdj++;
                }
                gameGrid[i][j].adjMines = numAdj;
            }
            numAdj = 0;
        }
    }

    return gameGrid;
}

void printGrid(int rows, int cols, Square** gameGrid) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d",gameGrid[i][j].adjMines);
        }
        printf("\n");
    }
}

void freeGridArr(int rows, Square*** gameGrid) {
    for (int i = 0; i < rows; i++) {
        free((*gameGrid)[i]);
        (*gameGrid)[i] = NULL;
    }

    free(*gameGrid);
    *gameGrid = NULL;
}

void clickedSquare(int rows, int cols, Square** gameGrid, int rowIdx, int colIdx, LinkedList* queue) {
    int isBomb = checkForBomb(gameGrid, rowIdx, colIdx);
    if (isBomb) {
        gameGrid[rowIdx][colIdx].revealed = TRUE;
        loseEvent();
    }
    else {
        revealSquare(rows, cols, gameGrid, rowIdx, colIdx, queue);
        while (queue->count != 0) {
            void* firstInQueue = removeFirst(queue);
            revealSquare(rows, cols, gameGrid, ((Square*)firstInQueue)->rowIdx, ((Square*)firstInQueue)->colIdx, queue);
            // Testing reveals
            //((Square*)firstInQueue)->adjMines = 8;
            //((Square*)firstInQueue)->adjMines = 8;
        }
    }
}

int checkForBomb(Square** gameGrid, int rowIdx, int colIdx) {
    int isBomb = FALSE;
    if (gameGrid[rowIdx][colIdx].isMine == TRUE) {
        isBomb = TRUE;
    }
    return isBomb;
}

void loseEvent(void) {
    printf("YOU LOSE");i
    // REVEAL MINES

}

void revealSquare(int rows, int cols, Square** gameGrid, int rowIdx, int colIdx, LinkedList* queue) {
    gameGrid[rowIdx][colIdx].revealed = TRUE;
    revealAdjacent(rows, cols, gameGrid, rowIdx, colIdx, queue);
}

void revealAdjacent(int rows, int cols, Square** gameGrid, int rowIdx, int colIdx, LinkedList* queue) {
    if (rowIdx != 0 && colIdx != 0) {
        if (gameGrid[rowIdx - 1][colIdx - 1].adjMines == 0 && 
                gameGrid[rowIdx - 1][colIdx - 1].visited == FALSE) {
            gameGrid[rowIdx - 1][colIdx - 1].revealed = TRUE;
            markVisited(gameGrid, rowIdx - 1, colIdx - 1, queue);
        }
    }
    if (rowIdx != 0) {
        if(gameGrid[rowIdx - 1][colIdx].adjMines == 0 &&
                gameGrid[rowIdx - 1][colIdx].visited == FALSE) {
            gameGrid[rowIdx - 1][colIdx].revealed = TRUE;
            markVisited(gameGrid, rowIdx - 1, colIdx, queue);
        }
    }
    if (rowIdx != 0 && colIdx != cols - 1) { 
        if(gameGrid[rowIdx - 1][colIdx + 1].adjMines == 0 && 
                gameGrid[rowIdx - 1][colIdx + 1].visited == FALSE) {
            gameGrid[rowIdx - 1][colIdx + 1].revealed = TRUE;
            markVisited(gameGrid, rowIdx - 1, colIdx + 1, queue);
        }
    }
    if (colIdx != cols - 1) {
        if (gameGrid[rowIdx][colIdx + 1].adjMines == 0 && 
                gameGrid[rowIdx][colIdx + 1].visited == FALSE) {
            gameGrid[rowIdx][colIdx + 1].revealed = TRUE;
            markVisited(gameGrid, rowIdx, colIdx + 1, queue);
        }
    }
    if (rowIdx != rows - 1 && colIdx != cols - 1) {
        if(gameGrid[rowIdx + 1][colIdx + 1].adjMines == 0 &&
                gameGrid[rowIdx + 1][colIdx + 1].visited == FALSE) {
            gameGrid[rowIdx + 1][colIdx + 1].revealed = TRUE;
            markVisited(gameGrid, rowIdx + 1, colIdx + 1, queue);
        }
    }
    if (rowIdx != rows - 1) {
        if(gameGrid[rowIdx + 1][colIdx].adjMines == 0 && 
                gameGrid[rowIdx + 1][colIdx].visited == FALSE) {
            gameGrid[rowIdx + 1][colIdx].revealed = TRUE;
            markVisited(gameGrid, rowIdx + 1, colIdx, queue);
        }
    }
    if (rowIdx != rows - 1 && colIdx != 0 ) {
        if(gameGrid[rowIdx + 1][colIdx - 1].adjMines == 0 &&
                gameGrid[rowIdx + 1][colIdx - 1].visited == FALSE) {
            gameGrid[rowIdx + 1][colIdx - 1].revealed = TRUE;
            markVisited(gameGrid, rowIdx + 1, colIdx - 1, queue);
        }
    }
    if (colIdx != 0 ) {
        if(gameGrid[rowIdx][colIdx - 1].adjMines == 0 && 
                gameGrid[rowIdx][colIdx - 1].visited == FALSE) {
            gameGrid[rowIdx][colIdx - 1].revealed = TRUE;
            markVisited(gameGrid, rowIdx, colIdx - 1, queue);
        }
    }
}

void markVisited(Square** gameGrid, int rowIdx, int colIdx, LinkedList* queue) {
    gameGrid[rowIdx][colIdx].visited = TRUE;
    insertLast(queue, (void*)&gameGrid[rowIdx][colIdx]);
}

