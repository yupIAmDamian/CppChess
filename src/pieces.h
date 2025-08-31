#pragma once
#include <string>
#include <vector>



extern const char* piecesNames[6];

const std::vector<std::vector<int>> pawnMoves;
const std::vector<std::vector<int>> bishopMoves;
const std::vector<std::vector<int>> knightMoves;
const std::vector<std::vector<int>> rookMoves;
const std::vector<std::vector<int>> queenMoves;
const std::vector<std::vector<int>> kingMoves;

std::string GetPieceImagePath(int pieceCol, int piecePos);

std::vector<std::vector<int>> GetPiecePossibleMoves(int pieceType);