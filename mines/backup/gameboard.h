/*
FILE: gameboard.h
AUTHOR: Michael Durkan
PURPOSE: Function prototypes for gameboard.c functions
LASTMOD: 15/11/24 
*/

#ifndef GAMEBOARD_H
#define GAMEBOARD_H

#include "linkedList.h"

typedef struct Square {
   int visited;
   int adjMines;
   int isMine;
   int revealed;
   int rowIdx;
   int colIdx;
} Square;

Square** makeGridArr(int rows, int cols);
void freeGridArr(int rows, Square*** gameGrid);
Square** initFillGrid(int rows, int cols, Square** gameGrid);
Square** placeMines(int rows, int cols, int numMines, Square** gameGrid);
void printGrid(int rows, int cols, Square** gameGrid);
Square** initAdjNumsTop(int rows, int cols, Square** gameGrid);
Square** initAdjNumsBot(int rows, int cols, Square** gameGrid);
Square** initAdjNumsLeft(int rows, int cols, Square** gameGrid);
Square** initAdjNumsRight(int rows, int cols, Square** gameGrid);
Square** initAdjNumsMid(int rows, int cols, Square** gameGrid);
void clickedSquare(int rows, int cols, Square** gameGrid, int rowIdx, int colIdx, LinkedList* queue);
int checkForBomb(Square** gameGrid, int rowIdx, int colIdx);
void revealSquare(int rows, int cols, Square** gameGrid, int rowIdx, int colIdx, LinkedList* queue);
void revealAdjacent(int rows, int cols, Square** gameGrid, int rowIdx, int colIdx, LinkedList* queue);
void markVisited(Square** gameGrid, int rowIdx, int colIdx, LinkedList* queue);
void loseEvent(void);

#endif
