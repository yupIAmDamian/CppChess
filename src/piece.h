#pragma once
#include <raylib.h>
#include <vector>

class Piece
{
private:
    int x;
    int y;
    int realX, realY;
    int pieceCol;
    int pieceType;
    int moveCount;
    char *whitePieces[6];
    char *blackPieces[6];
    Texture2D texture;
    bool exists = false;

public:
    Piece();
    Piece(int pieceCol, int piecePos, int x, int y);
    void Draw(int x, int y);
    std::vector<std::vector<int>> showPossibleMoves();
    bool IsEmpty() const { return !exists; };
    int GetX() const { return x; };
    int GetY() const { return y; };
    int GetMoveCount() const { return moveCount; };
    void IncrementMoveCount() { moveCount++; }
    void SetPosition(int newX, int newY)
    {
        this->x = newX;
        this->y = newY;
    }
    bool CheckCollision(int x, int y) const
    {
        return (x >= realX && x <= realX + texture.width * 2.5f &&
                y <= realY + texture.height * 2.5f && y >= realY);
    }
    int GetColor() const { return pieceCol; };
    int GetType() const { return pieceType; };
    int *GetPiece() const { return new int[2]{pieceCol, pieceType}; };
};