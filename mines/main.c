/*
FILE: main.c
AUTHOR: Michael Durkan
PURPOSE: Main file executable
LASTMOD: 15/11/24 
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <math.h>
#include <time.h>
#include "gameboard.h"
#include "random.h"
#include "constants.h"
#include "linkedList.h"
#include "macros.h"
#include "window.h"

int gameIsRunning = FALSE;
SDL_Window* window = NULL;
SDL_Renderer* renderer = NULL;
int lastFrameTime = 0;

struct box {
    float x;
    float y;
    float width;
    float height;
    int rowIdx;
    int colIdx;
} box;

struct button {
    float x;
    float y;
    float width;
    float height;
} button;


int main(void){

    // Get difficulty from user
    // Easy only currently
    int rows = 9;
    int cols = 9;
    int numMines = 10;
    int numFlags = numMines;
    int* flagsPointer = &numFlags;
    int difficulty = 1;
    int* diffPtr = &difficulty;
    int win = FALSE;
    int loss = FALSE;
    Smiley button;
    Smiley* smilePtr = &button;

    // Initialize the grid array
    Square** gameGrid = makeGridArr(rows, cols);
   
    // Seed random gen
    initRandom();

    // Fill grid with 0's
    gameGrid = initFillGrid(rows, cols, gameGrid);

    // Place Mines
    gameGrid = placeMines(rows, cols, numMines, gameGrid);
  
    // Initialize adjacent mine counts
    gameGrid = initAdjNums(rows, cols, gameGrid);
    
    printGrid(rows, cols, gameGrid);

    // Create Queue for unvisited squares
    LinkedList* queue = createLL();
    
    // Commence Game loop + window
    gameIsRunning = initializeWindow();
    
    // Initalize Smiley button
    drawSmiley(smilePtr);

    setup();

    while (gameIsRunning && win == FALSE && loss == FALSE) {
        processInput(rows, cols, gameGrid, queue, flagsPointer, diffPtr);
        update();
        render(rows, cols, gameGrid, numFlags, diffPtr, smilePtr);
        win = checkForWin(numMines, gameGrid, rows, cols);
        loss = checkForLoss(gameGrid, rows, cols);
    }

    if(win == TRUE) {
        printf("YOU WIN");
    }

    if(loss == TRUE) {
        printf("YOU LOSE");
    }

    destroyWindow(window);
    
    freeLinkedList(queue); 

    freeGridArr(rows, &gameGrid);

    return 0;
}

int checkForLoss(Square** gameGrid, int rows, int cols){
    int hasLost = FALSE;
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (gameGrid[i][j].isMine == TRUE && gameGrid[i][j].revealed == TRUE) {
                hasLost = TRUE;
            }
        }
    }

    return hasLost;
}

int checkForWin(int numMines, Square** gameGrid, int rows, int cols) {
    int hasWon = FALSE;
    int numRevealed = 0;
    int numSquares = rows * cols;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (gameGrid[i][j].revealed == TRUE && gameGrid[i][j].isMine == FALSE) {
                numRevealed++;
            }
        }
    }
    if (numSquares - numRevealed == numMines) {
        hasWon = TRUE;
    }

    return hasWon;
}

void setup() {
    if(TTF_Init() == -1) {
        fprintf(stderr, "Error initializing TTF: %s\n", TTF_GetError());
        exit(1);
    }
    IMG_Init(IMG_INIT_PNG);
}

void processInput(int rows, int cols, Square** gameGrid, LinkedList* queue, int* flagsPointer, int* diffPtr) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                gameIsRunning = FALSE;
                break;
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE)
                    gameIsRunning = FALSE;
                break;
            case SDL_MOUSEBUTTONUP:
                if (event.button.button == SDL_BUTTON_LEFT && *diffPtr != 0) {
                    int mouseX = event.button.x;
                    int mouseY = event.button.y;

                    int boxWidth = WINDOW_WIDTH / cols;
                    int boxHeight = boxWidth;

                    int col = mouseX / boxWidth;
                    int row = (mouseY - 75 )/ boxHeight;

                    // Check bounds
                    if (row >= 0 && row < rows && col >= 0 && col < cols && mouseY >= 75) {
                        Square* square = &gameGrid[row][col];
                        printf("Square clicked at row %d, col %d\n", row, col);

                        if (!square->revealed && !square->flag) {
                            clickedSquare(rows, cols, gameGrid, row, col, queue, flagsPointer);
                        }
                    }
                }
                break;
            case SDL_MOUSEBUTTONDOWN:
                if (event.button.button == SDL_BUTTON_RIGHT && *diffPtr != 0) {
                    int mouseXR = event.button.x;
                    int mouseYR = event.button.y;

                    int boxWidthR = WINDOW_WIDTH / cols;
                    int boxHeightR = boxWidthR;

                    int colR = mouseXR / boxWidthR;
                    int rowR = (mouseYR - 75 )/ boxHeightR;

                    // Check bounds
                    if (rowR >= 0 && rowR < rows && colR >= 0 && colR < cols && mouseYR >= 75) {
                        Square* square = &gameGrid[rowR][colR];
                        printf("Square right clicked at row %d, col %d\n", rowR, colR);

                        if (!square->revealed && square->flag == FALSE) {
                            placeFlag(square, flagsPointer);
                        }
                        else if(square->flag) {
                            square->flag = FALSE;
                            (*flagsPointer)++;
                        }
                    }
                }
                /*if (event.button.button == SDL_BUTTON_LEFT) {
                    int mouseX = event.button.x;
                    int mouseY = event.button.y;

                    int boxWidth = WINDOW_WIDTH / cols;
                    int boxHeight = boxWidth;

                    int col = mouseX / boxWidth;
                    int row = (mouseY - 75 )/ boxHeight;

                    // Check bounds
                    if (row >= 0 && row < rows && col >= 0 && col < cols) {
                        Square* square = &gameGrid[row][col];
                        }
                    }
                }*/
                break;
        }
    }
}

void update() {
    // TODO: waste some time / sleep until we reach the frame target time
    //while (!SDL_TICKS_PASSED(SDL_GetTicks(), lastFrameTime + FRAME_TARGET_TIME));
   
    int timeToWait = FRAME_TARGET_TIME - (SDL_GetTicks() - lastFrameTime);

    if (timeToWait > 0 && timeToWait <= FRAME_TARGET_TIME) {
        SDL_Delay(timeToWait);
    }

    // Get a delta time factor converted to seconds to be used to update my objects
    //float deltaTime = (SDL_GetTicks() - lastFrameTime) / 1000.0f;

    lastFrameTime = SDL_GetTicks();

}

void render(int rows, int cols, Square** gameGrid, int numFlags, int* difficulty, Smiley* smilePtr) {
    
    TTF_Font* Sans = NULL;
    
    SDL_Surface* flagIcon = NULL;
    SDL_Texture* flagTex = NULL;

    SDL_Surface* smileSurf = NULL;
    SDL_Surface* coolSurf = NULL;
    SDL_Surface* oooSurf = NULL;
    SDL_Surface* sadSurf = NULL; 

    SDL_Texture* smileTex = NULL;
    SDL_Texture* coolTex = NULL;
    SDL_Texture* oooTex = NULL;
    SDL_Texture* sadTex = NULL;

    if (*(difficulty) == 0) {
            
        SDL_RenderClear(renderer);
        
        Sans = TTF_OpenFont("Sans.ttf", 12);

        SDL_Color White = {255, 255, 255};
       
        char mines[] = "MINES!";
        char easy[] = "EASY";
        char intermediate[] = "INTERMEDIATE";
        char expert[] = "EXPERT";
      
        //MINES
        
        SDL_Surface* minesSurface =
            TTF_RenderText_Solid(Sans, mines, White);
        SDL_Texture* minesMessage = SDL_CreateTextureFromSurface(renderer, minesSurface);
        
        SDL_Rect Mines_rect;
        Mines_rect.x = (WINDOW_WIDTH / 2) - 110;
        Mines_rect.y = -35;
        Mines_rect.w = 220;
        Mines_rect.h = 180;
        
        SDL_RenderCopy(renderer, minesMessage, NULL, &Mines_rect);
        
        SDL_FreeSurface(minesSurface);
        SDL_DestroyTexture(minesMessage);


        // EASY
        SDL_Surface* easySurface =
            TTF_RenderText_Solid(Sans, easy, White);
        SDL_Texture* easyMessage = SDL_CreateTextureFromSurface(renderer, easySurface);
        
        SDL_Rect Easy_rect;
        Easy_rect.x = (WINDOW_WIDTH / 2) - 50;
        Easy_rect.y = 90;
        Easy_rect.w = 100;
        Easy_rect.h = 110;
        
        SDL_RenderCopy(renderer, easyMessage, NULL, &Easy_rect);
        
        SDL_FreeSurface(easySurface);
        SDL_DestroyTexture(easyMessage);

        //INTERMEDIATE
        SDL_Surface* interSurface =
            TTF_RenderText_Solid(Sans, intermediate, White);
        SDL_Texture* interMessage = SDL_CreateTextureFromSurface(renderer, interSurface);
        
        SDL_Rect Inter_rect;
        Inter_rect.x = (WINDOW_WIDTH / 2) - 110;
        Inter_rect.y = 160;
        Inter_rect.w = 220;
        Inter_rect.h = 110;
        
        SDL_RenderCopy(renderer, interMessage, NULL, &Inter_rect);
        
        SDL_FreeSurface(interSurface);
        SDL_DestroyTexture(interMessage);

        //EXPERT
        SDL_Surface* expertSurface =
            TTF_RenderText_Solid(Sans, expert, White);
        SDL_Texture* expertMessage = SDL_CreateTextureFromSurface(renderer, expertSurface);
        
        SDL_Rect Expert_rect;
        Expert_rect.x = (WINDOW_WIDTH / 2) - 75;
        Expert_rect.y = 231;
        Expert_rect.w = 150;
        Expert_rect.h = 110;
        
        SDL_RenderCopy(renderer, expertMessage, NULL, &Expert_rect);
        
        SDL_FreeSurface(expertSurface);
        SDL_DestroyTexture(expertMessage);


        SDL_RenderPresent(renderer);
        TTF_CloseFont(Sans);
    }
    else {

        // load the flag image into memory using SDL_image library function
        flagIcon = IMG_Load("resources/flag.png");

        flagTex = SDL_CreateTextureFromSurface(renderer, flagIcon);
        
        // struct to hold the position and size of the sprite
        SDL_Rect flagDest;

        // get the dimensions of texture
        SDL_QueryTexture(flagTex, NULL, NULL, &flagDest.w, &flagDest.h);

        // position the sprite at the bottom center of the window
        // origin is the top left corner, positive y is down
        flagDest.x = (WINDOW_WIDTH - flagDest.w) / 2;

        // Loading smiley sprites
            // load the flag image into memory using SDL_image library function
        smileSurf = IMG_Load("resources/smile.png");
        coolSurf = IMG_Load("resources/cool.png");
        oooSurf = IMG_Load("resources/oooo.png");
        sadSurf = IMG_Load("resources/sad.png");

        smileTex = SDL_CreateTextureFromSurface(renderer, smileSurf);
        coolTex = SDL_CreateTextureFromSurface(renderer, coolSurf);
        oooTex = SDL_CreateTextureFromSurface(renderer, oooSurf);
        sadTex = SDL_CreateTextureFromSurface(renderer, sadSurf);
        
            // get the dimensions of texture
        SDL_QueryTexture(smileTex, NULL, NULL, &smilePtr->rect.w, &smilePtr->rect.h);
        SDL_QueryTexture(coolTex, NULL, NULL, &smilePtr->rect.w, &smilePtr->rect.h);
        SDL_QueryTexture(oooTex, NULL, NULL, &smilePtr->rect.w, &smilePtr->rect.h);
        SDL_QueryTexture(sadTex, NULL, NULL, &smilePtr->rect.w, &smilePtr->rect.h);
       
        

        // Flag Counter Surface, Rect

        Sans = TTF_OpenFont("Sans.ttf", 16);

        SDL_Color White = {255, 255, 255};
        
        int length1 = snprintf(NULL, 0, "%d", numFlags);
        char* str1 = malloc(length1 + 1);
        snprintf(str1, length1 + 1, "%d", numFlags);
        
        SDL_Surface* flagSurface =
            TTF_RenderText_Solid(Sans, str1, White);
        SDL_Texture* flagMessage = SDL_CreateTextureFromSurface(renderer, flagSurface);
        
        free(str1);

        SDL_Rect Flag_rect;
        Flag_rect.x = 10;
        Flag_rect.y = 10;
        Flag_rect.w = 50;
        Flag_rect.h = 70;
        
        // Timer Surface, Rect

        static int frameCount = 0;
        frameCount++;
        int counter = frameCount / 60;

        int length2 = snprintf(NULL, 0, "%d", counter);
        char* str2 = malloc(length2 + 1);
        snprintf(str2, length2 + 1, "%d", counter);
        
        SDL_Surface* countSurface =
            TTF_RenderText_Solid(Sans, str2, White);
        SDL_Texture* countMessage = SDL_CreateTextureFromSurface(renderer, countSurface);
        
        free(str2);

        SDL_Rect Count_rect;
        Count_rect.x = WINDOW_WIDTH - 60;
        Count_rect.y = 10;
        Count_rect.w = 50;
        Count_rect.h = 70;

        // Rendering Squares 

        SDL_SetRenderDrawColor(renderer, 169, 169, 169, 255);
        SDL_RenderClear(renderer);


        for(int i = 0; i < rows; i++) {
            for(int j = 0; j < cols; j++) {
                Square* square = &gameGrid[i][j];
                    
                if (square->revealed) {
                    SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);
                }
                else {
                    SDL_SetRenderDrawColor(renderer, 211, 211, 211, 255);
                }
                 
                SDL_RenderFillRect(renderer, &(square->rect));
            
                
                SDL_SetRenderDrawColor(renderer, 54, 69, 79, 255);
                SDL_RenderDrawRect(renderer, &square->rect);
                
                if (square->flag) {
                    flagDest.w = flagIcon->w;
                    flagDest.h = flagIcon->h;
                    flagDest.x = square->rect.x + (square->rect.w - flagDest.w) / 2;
                    flagDest.y = square->rect.y + (square->rect.h - flagDest.h) / 2;
                    
                    SDL_RenderCopy(renderer, flagTex, NULL, &flagDest);

                     
                }

                if(square->revealed && square->adjMines > 0) {
                    char adjMinesStr[2];
                    snprintf(adjMinesStr, sizeof(adjMinesStr), "%d", square->adjMines);
                    
                    SDL_Surface* textSurface = TTF_RenderText_Solid(Sans, adjMinesStr, White);
                    SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);

                    SDL_Rect textRect;
                    textRect.w = textSurface->w;
                    textRect.h = textSurface->h;
                    textRect.x = square->rect.x + (square->rect.w - textRect.w) / 2;
                    textRect.y = square->rect.y + (square->rect.h - textRect.h) / 2;

                    SDL_RenderCopy(renderer, textTexture, NULL, &textRect);

                    SDL_FreeSurface(textSurface);
                    SDL_DestroyTexture(textTexture);
                }
            }
        }
        
        SDL_RenderCopy(renderer, smileTex, NULL, &(smilePtr->rect));
        
        SDL_RenderCopy(renderer, flagMessage, NULL, &Flag_rect);
        
        SDL_RenderCopy(renderer, countMessage, NULL, &Count_rect);
       
        // Free surfaces
        if(smileSurf != NULL) {
            SDL_FreeSurface(smileSurf);
        }
        if(smileTex != NULL) {
            SDL_DestroyTexture(smileTex); 
        }
        if(oooSurf != NULL) {
            SDL_FreeSurface(oooSurf);
        }
        if(oooTex != NULL) {
            SDL_DestroyTexture(oooTex); 
        }
        if (sadSurf != NULL) {
            SDL_FreeSurface(sadSurf);
        }
        if (sadTex != NULL) {
            SDL_DestroyTexture(sadTex); 
        }
        if (coolSurf != NULL) {
            SDL_FreeSurface(coolSurf);
        }
        if (coolTex != NULL) {
            SDL_DestroyTexture(coolTex); 
        }
        if (flagIcon != NULL) {
            SDL_FreeSurface(flagIcon);
        }
        if (flagTex != NULL ) {
            SDL_DestroyTexture(flagTex); 
        }
        SDL_FreeSurface(countSurface);
        SDL_DestroyTexture(countMessage);

        if (flagSurface != NULL) {
            SDL_FreeSurface(flagSurface);
        }
        if (flagMessage != NULL) {
            SDL_DestroyTexture(flagMessage);
        }

        SDL_RenderPresent(renderer);
        TTF_CloseFont(Sans);
    }
}

void destroyWindow() {
    TTF_Quit();
    IMG_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int initializeWindow(void)
{
    int nonErrState;

    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        fprintf(stderr, "Error initializing SDL.\n");
        nonErrState = FALSE;
    }
    else {
        window = SDL_CreateWindow(
            NULL,
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            WINDOW_WIDTH,
            WINDOW_HEIGHT,0
        );
        if (!window) {
            fprintf(stderr, "Error creating SDL Window.\n");
            nonErrState = FALSE;
        }
        else {
            renderer = SDL_CreateRenderer(window, -1, 0);
            if (!renderer) {
                fprintf(stderr, "Error creating SDL Renderer.\n");
                nonErrState = FALSE;
            }
            else {
                nonErrState = TRUE;
            }
        }
    }
    return nonErrState;
}
