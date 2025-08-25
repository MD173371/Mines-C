#ifndef WINDOW_H
#define WINDOW_H



void setup();
void processInput(int rows, int cols, Square** gameGrid, LinkedList* queue, int* flagsPointer, int* diffPtr);
void update();
void render(int rows, int cols, Square** gameGrid, int numFlags, int* difficulty, Smiley* smilePtr);
void destroyWindow();
int initializeWindow(void);
int checkForWin(int numMines, Square** gameGrid, int rows, int cols);
int checkForLoss(Square** gameGrid, int rows, int cols);

#endif
