#include "piece.h"
#include <string>
#include <vector>

const char* piecesNames[6] = {"Pawn", "Bishop", "Knight", "Rook", "Queen", "King"};

const std::vector<std::vector<int>> pawnMoves = {{1, 0, 0, 0}, {2, 0, 0, 1}, {1,1,0,2},  {1,-1,0,2}};
const std::vector<std::vector<int>> bishopMoves = {{1, 1, 1}, {1, -1, 1}, {-1, 1, 1}, {-1, -1, 1}};
const std::vector<std::vector<int>> knightMoves = {{2, 1, 0}, {2, -1, 0}, {-2, 1, 0}, {-2, -1, 0}, {1, 2, 0}, {1, -2, 0}, {-1, 2, 0}, {-1, -2, 0}}; 
const std::vector<std::vector<int>> rookMoves = {{1, 0, 1}, {-1, 0, 1}, {0, 1, 1}, {0, -1, 1}}; 
const std::vector<std::vector<int>> queenMoves = {{1, 1, 1}, {1, -1, 1}, {-1, 1, 1}, {-1, -1, 1}, {1, 0, 1}, {-1, 0, 1}, {0, 1, 1}, {0, -1, 1}}; 
const std::vector<std::vector<int>> kingMoves = {{1, 1, 0}, {1, -1, 0}, {-1, 1, 0}, {-1, -1, 0}, {1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}}; 

std::string GetPieceImagePath(int pieceCol, int pieceType) {
    return std::string("sprites/16x32_pieces/") +
           (pieceCol == 0 ? "W_" : "B_") +
           piecesNames[pieceType]+ ".png";
}

std::vector<std::vector<int>> GetPiecePossibleMoves(int pieceType) {
    switch (pieceType) {
        case 0:
            return pawnMoves;
        case 1: 
            return bishopMoves;
        case 2: 
            return knightMoves;
        case 3:
            return rookMoves;
        case 4: 
            return queenMoves;
        case 5:
            return kingMoves;
        default:
            return {};
    }
}
