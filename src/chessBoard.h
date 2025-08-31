#pragma once
#include <raylib.h>
#include "piece.h"


class Board{
    private:
        int board[8][8];
        int movesBoard[8][8];
        Piece piecesPos[8][8];
        Piece selectedPiece;
        int turns;
        int gameOver;
        int tileSize;
        bool pieceSelection;
        Color blackCol;
        Color whiteCol;
        Color selectCol;
        Color movesCol;
        int pawnX, pawnY;


        void initializePieces();
        void initializeBoard();
        void clearMovesBoard();
        bool checkWin();
    public:
        Board();
        void Draw();
        void DrawPieces();
        void DrawMovesBoard();
        void DrawInfo();
        void GameLogic();
        void ChoosePiece();
};

