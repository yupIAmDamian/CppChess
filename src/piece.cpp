#include "piece.h"
#include "pieces.h"
#include <raylib.h>
#include <vector>


Piece::Piece(){
    x = 0;
    y = 0;
    exists = false;
    moveCount = 0;
}

Piece::Piece(int pieceCol, int pieceType, int y,int x ){
    this->x = x;
    this->y = y;
    this-> pieceType = pieceType;
    this-> pieceCol = pieceCol;
    Image image = LoadImage(GetPieceImagePath(pieceCol, pieceType).c_str());     
    texture = LoadTextureFromImage(image);      
    UnloadImage(image); 
    exists = true;
    moveCount = 0;
}

void Piece::Draw(int x, int y){
    realX = x;
    realY = y;
    DrawTextureEx(
                texture,
                {(float)x + texture.width/2, (float)y - texture.height},
                0.0f,
                2.5f,
                WHITE
    );
}

std::vector<std::vector<int>> Piece::showPossibleMoves(){
    return GetPiecePossibleMoves(pieceType);
}