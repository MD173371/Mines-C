/*
FILE: gameboard.c
AUTHOR: Michael Durkan
PURPOSE: Functions for creation of gameboard and its usage
LASTMOD: 15/11/24 
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include "constants.h"
#include "gameboard.h"
#include "linkedList.h"
#include "macros.h"
#include "random.h"

void drawSmiley(Smiley* smilePtr) {
    smilePtr->smile = TRUE;
    smilePtr->ooo = FALSE;
    smilePtr->lost = FALSE;
    smilePtr->cool = FALSE;
   
    smilePtr->rect.x = (WINDOW_WIDTH / 2) - 25;
    smilePtr->rect.y = 20;
    smilePtr->rect.w = 50;
    smilePtr->rect.h = 50;
    
}

Square** makeGridArr(int rows, int cols) {
    Square** gameGrid;

    gameGrid = (Square**)malloc(sizeof(Square*) * rows);

    for (int i = 0; i < rows; i++) {
        gameGrid[i] = (Square*)malloc(sizeof(Square) * cols);
    }

    return gameGrid;
}

Square** initFillGrid(int rows, int cols, Square** gameGrid) {
    int boxWidth = WINDOW_WIDTH / rows;
    int boxHeight = WINDOW_WIDTH / rows;


    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) { 
            gameGrid[i][j].isMine = FALSE;
            gameGrid[i][j].visited = FALSE;
            gameGrid[i][j].revealed = FALSE;
            gameGrid[i][j].adjMines = 0;
            gameGrid[i][j].rowIdx = i;
            gameGrid[i][j].colIdx = j;
            gameGrid[i][j].flag = FALSE;

            
            gameGrid[i][j].rect.x = j * boxWidth;
            gameGrid[i][j].rect.y = 75 + i * boxHeight;
            gameGrid[i][j].rect.w = boxWidth;
            gameGrid[i][j].rect.h = boxHeight;
            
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

Square** initAdjNums(int rows, int cols, Square** gameGrid) {
    int numAdj = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (gameGrid[i][j].adjMines == 0) {
                if (i != 0) {
                    if (j != 0) {
                        if (gameGrid[i - 1][j - 1].isMine == TRUE) {
                            numAdj++;
                        }
                    }
                    if (gameGrid[i - 1][j].isMine == TRUE) {
                        numAdj++;
                    }
                    if (j != cols - 1) {
                        if (gameGrid[i - 1][j + 1].isMine == TRUE) {
                            numAdj++;
                        }
                    }
                }
                if (i != rows - 1) {
                    if (j != 0) {
                        if (gameGrid[i + 1][j - 1].isMine == TRUE) {
                            numAdj++;
                        }
                    }
                    if (gameGrid[i + 1][j].isMine == TRUE) {
                        numAdj++;
                    }
                    if (j != cols - 1) {
                        if (gameGrid[i + 1][j + 1].isMine == TRUE) {
                            numAdj++;
                        }
                    }
                }
                if (j != 0) {
                    if (gameGrid[i][j - 1].isMine == TRUE) {
                        numAdj++;
                    }
                }
                if (j != cols - 1) {
                    if (gameGrid[i][j + 1].isMine == TRUE) {
                        numAdj++;
                    }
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

void clickedSquare(int rows, int cols, Square** gameGrid, int rowIdx, int colIdx, LinkedList* queue, int* flagsPointer) {
    int isBomb = checkForBomb(gameGrid, rowIdx, colIdx);
    if (isBomb) {
        gameGrid[rowIdx][colIdx].revealed = TRUE;
        loseEvent();
    }
    else {
        revealSquare(rows, cols, gameGrid, rowIdx, colIdx, queue, flagsPointer);
        while (queue->count != 0) {
            void* firstInQueue = removeFirst(queue);
            revealSquare(rows, cols, gameGrid, ((Square*)firstInQueue)->rowIdx, ((Square*)firstInQueue)->colIdx, queue, flagsPointer);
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
    printf("YOU LOSE");
    // REVEAL MINES

}

void revealSquare(int rows, int cols, Square** gameGrid, int rowIdx, int colIdx, LinkedList* queue, int* flagsPointer) {
    gameGrid[rowIdx][colIdx].revealed = TRUE;
    if (gameGrid[rowIdx][colIdx].adjMines == 0) {
        revealAdjacent(rows, cols, gameGrid, rowIdx, colIdx, queue, flagsPointer);
    }
}

void revealAdjacent(int rows, int cols, Square** gameGrid, int rowIdx, int colIdx, LinkedList* queue, int* flagsPointer) {
    if (rowIdx != 0 && colIdx != 0) {
        if (gameGrid[rowIdx - 1][colIdx - 1].isMine == FALSE && 
                gameGrid[rowIdx - 1][colIdx - 1].visited == FALSE) {
            gameGrid[rowIdx - 1][colIdx - 1].revealed = TRUE;
            markVisited(gameGrid, rowIdx - 1, colIdx - 1, queue); 
            if (gameGrid[rowIdx - 1][colIdx - 1].flag == TRUE) {
                gameGrid[rowIdx - 1][colIdx - 1].flag = FALSE;
                (*flagsPointer)++;
            }
            
        }
    }
    if (rowIdx != 0) {
        if(gameGrid[rowIdx - 1][colIdx].isMine == FALSE &&
                gameGrid[rowIdx - 1][colIdx].visited == FALSE) {
            gameGrid[rowIdx - 1][colIdx].revealed = TRUE;
            if (gameGrid[rowIdx - 1][colIdx].flag == TRUE) {
                gameGrid[rowIdx - 1][colIdx].flag = FALSE;
                (*flagsPointer)++;
            }
            markVisited(gameGrid, rowIdx - 1, colIdx, queue);
        }
    }
    if (rowIdx != 0 && colIdx != cols - 1) { 
        if(gameGrid[rowIdx - 1][colIdx + 1].isMine == FALSE && 
                gameGrid[rowIdx - 1][colIdx + 1].visited == FALSE) {
            gameGrid[rowIdx - 1][colIdx + 1].revealed = TRUE;
            if (gameGrid[rowIdx - 1][colIdx + 1].flag == TRUE) {
                gameGrid[rowIdx - 1][colIdx + 1].flag = FALSE;
                (*flagsPointer)++;
            }
            markVisited(gameGrid, rowIdx - 1, colIdx + 1, queue);
        }
    }
    if (colIdx != cols - 1) {
        if (gameGrid[rowIdx][colIdx + 1].isMine == FALSE && 
                gameGrid[rowIdx][colIdx + 1].visited == FALSE) {
            gameGrid[rowIdx][colIdx + 1].revealed = TRUE;
            if (gameGrid[rowIdx][colIdx + 1].flag == TRUE) {
                gameGrid[rowIdx][colIdx + 1].flag = FALSE;
                (*flagsPointer)++;
            }
            markVisited(gameGrid, rowIdx, colIdx + 1, queue);
        }
    }
    if (rowIdx != rows - 1 && colIdx != cols - 1) {
        if(gameGrid[rowIdx + 1][colIdx + 1].isMine == FALSE &&
                gameGrid[rowIdx + 1][colIdx + 1].visited == FALSE) {
            gameGrid[rowIdx + 1][colIdx + 1].revealed = TRUE;
            if (gameGrid[rowIdx + 1][colIdx + 1].flag == TRUE) {
                gameGrid[rowIdx + 1][colIdx + 1].flag = FALSE;
                (*flagsPointer)++;
            }
            markVisited(gameGrid, rowIdx + 1, colIdx + 1, queue);
        }
    }
    if (rowIdx != rows - 1) {
        if(gameGrid[rowIdx + 1][colIdx].isMine == FALSE && 
                gameGrid[rowIdx + 1][colIdx].visited == FALSE) {
            gameGrid[rowIdx + 1][colIdx].revealed = TRUE;
            if (gameGrid[rowIdx + 1][colIdx].flag == TRUE) {
                gameGrid[rowIdx + 1][colIdx].flag = FALSE;
                (*flagsPointer)++;
            }
            markVisited(gameGrid, rowIdx + 1, colIdx, queue);
        }
    }
    if (rowIdx != rows - 1 && colIdx != 0 ) {
        if(gameGrid[rowIdx + 1][colIdx - 1].isMine == FALSE &&
                gameGrid[rowIdx + 1][colIdx - 1].visited == FALSE) {
            gameGrid[rowIdx + 1][colIdx - 1].revealed = TRUE;
            if (gameGrid[rowIdx + 1][colIdx - 1].flag == TRUE) {
                gameGrid[rowIdx + 1][colIdx - 1].flag = FALSE;
                (*flagsPointer)++;
            }
            markVisited(gameGrid, rowIdx + 1, colIdx - 1, queue);
        }
    }
    if (colIdx != 0 ) {
        if(gameGrid[rowIdx][colIdx - 1].isMine == FALSE && 
                gameGrid[rowIdx][colIdx - 1].visited == FALSE) {
            gameGrid[rowIdx][colIdx - 1].revealed = TRUE;
            if (gameGrid[rowIdx][colIdx - 1].flag == TRUE) {
                gameGrid[rowIdx][colIdx - 1].flag = FALSE;
                (*flagsPointer)++;
            }
            markVisited(gameGrid, rowIdx, colIdx - 1, queue);
        }
    }
}

void markVisited(Square** gameGrid, int rowIdx, int colIdx, LinkedList* queue) {
    gameGrid[rowIdx][colIdx].visited = TRUE;
    if(gameGrid[rowIdx][colIdx].adjMines == 0) {
        insertLast(queue, (void*)&gameGrid[rowIdx][colIdx]);
    }
}

void placeFlag(Square* square, int* flagsPointer) {
    square->flag = TRUE;
    (*flagsPointer)--;
}
