/*
FILE: gameboard.h
AUTHOR: Michael Durkan
PURPOSE: Function prototypes for gameboard.c functions
LASTMOD: 15/11/24 
*/

#ifndef GAMEBOARD_H
#define GAMEBOARD_H

#include "linkedList.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

typedef struct Square {
   int visited;
   int adjMines;
   int isMine;
   int revealed;
   int rowIdx;
   int colIdx;
   int flag;
   SDL_Rect rect;
} Square;

typedef struct Smiley {
    int smile;
    int ooo;
    int lost;
    int cool;
    SDL_Rect rect;
} Smiley;

void drawSmiley(Smiley* smilePtr);
Square** makeGridArr(int rows, int cols);
void freeGridArr(int rows, Square*** gameGrid);
Square** initFillGrid(int rows, int cols, Square** gameGrid);
Square** placeMines(int rows, int cols, int numMines, Square** gameGrid);
void printGrid(int rows, int cols, Square** gameGrid);
Square** initAdjNums(int rows, int cols, Square** gameGrid);
void clickedSquare(int rows, int cols, Square** gameGrid, int rowIdx, int colIdx, LinkedList* queue, int* flagsPointer);
int checkForBomb(Square** gameGrid, int rowIdx, int colIdx);
void revealSquare(int rows, int cols, Square** gameGrid, int rowIdx, int colIdx, LinkedList* queue, int* flagsPointer);
void revealAdjacent(int rows, int cols, Square** gameGrid, int rowIdx, int colIdx, LinkedList* queue, int* flagsPointer);
void markVisited(Square** gameGrid, int rowIdx, int colIdx, LinkedList* queue);
void loseEvent(void);
void placeFlag(Square* square, int* flagsPointer);

#endif
