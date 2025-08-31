#include "chessBoard.h"
#include <raylib.h>
#include <iostream>
using namespace std;

int main() 
{    
    constexpr int screenWidth = 680;
    constexpr int screenHeight = 480;
    

    InitWindow(screenWidth, screenHeight, "Chess");
    SetTargetFPS(60);
    Board ChessBoard;
    SetTraceLogLevel(LOG_NONE);

    while (!WindowShouldClose())
    {   
        BeginDrawing();
        ClearBackground(LIGHTGRAY);
        ChessBoard.Draw();
        ChessBoard.DrawMovesBoard();
        ChessBoard.DrawPieces();
        ChessBoard.GameLogic();
        ChessBoard.DrawInfo();
        ChessBoard.ChoosePiece();
        EndDrawing();
    }
    
    CloseWindow();
}