#include "chessBoard.h"
#include <raylib.h>
#include "piece.h"
#include <iostream>
using namespace std;

template <typename Func>
void forEachSquare(Func func)
{
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            func(row, col);
        }
    }
}

void Board::initializePieces()
{
    piecesPos[0][0] = Piece(1, 3, 0, 0);
    piecesPos[0][1] = Piece(1, 2, 0, 1);
    piecesPos[0][2] = Piece(1, 1, 0, 2);
    piecesPos[0][3] = Piece(1, 5, 0, 3);
    piecesPos[0][4] = Piece(1, 4, 0, 4);
    piecesPos[0][5] = Piece(1, 1, 0, 5);
    piecesPos[0][6] = Piece(1, 2, 0, 6);
    piecesPos[0][7] = Piece(1, 3, 0, 7);
    for (int pos = 0; pos < 8; pos++)
    {
        piecesPos[1][pos] = Piece(1, 0, 1, pos);
    };

    piecesPos[7][0] = Piece(0, 3, 7, 0);
    piecesPos[7][1] = Piece(0, 2, 7, 1);
    piecesPos[7][2] = Piece(0, 1, 7, 2);
    piecesPos[7][3] = Piece(0, 5, 7, 3);
    piecesPos[7][4] = Piece(0, 4, 7, 4);
    piecesPos[7][5] = Piece(0, 1, 7, 5);
    piecesPos[7][6] = Piece(0, 2, 7, 6);
    piecesPos[7][7] = Piece(0, 3, 7, 7);
    for (int pos = 0; pos < 8; pos++)
    {
        piecesPos[6][pos] = Piece(0, 0, 6, pos);
    };
}

void Board::initializeBoard()
{
    forEachSquare([this](int row, int col)
                  {
                      if ((row + col) % 2 == 0)
                      {
                          board[row][col] = 1;
                      }
                      else
                      {
                          board[row][col] = 0;
                      } });
}

void Board::clearMovesBoard()
{
    forEachSquare([this](int row, int col)
                  { movesBoard[row][col] = 0; });
}

Board::Board()
{
    blackCol = {0, 0, 0, 255};
    whiteCol = {255, 255, 255, 255};
    selectCol = {0, 0, 255, 100};
    movesCol = {255, 0, 0, 100};
    tileSize = 60;
    turns = 0;
    gameOver = 0;
    pieceSelection = false;

    initializeBoard();
    initializePieces();
    clearMovesBoard();
    selectedPiece = Piece();
};

void Board::Draw()
{
    forEachSquare([this](int row, int col)
                  {
        Color *color;
        if (board[row][col] == 1)
        {
            color = &blackCol;
        }
        else if (board[row][col] == 0)
        {
            color = &whiteCol;
        }
        DrawRectangle(row * tileSize, col * tileSize, tileSize, tileSize, *color); });
}

void Board::DrawMovesBoard()
{
    forEachSquare([this](int row, int col)
                  {
                      Color *color;
                      if (movesBoard[row][col] == 1)
                      {
                          color = &movesCol;
                          DrawRectangle(row * tileSize, col * tileSize, tileSize, tileSize, *color);
                      }
                      else if (movesBoard[row][col] == 2)
                      {
                          color = &selectCol;
                          DrawRectangle(row * tileSize, col * tileSize, tileSize, tileSize, *color);
                      } });
}

void Board::DrawPieces()
{
    forEachSquare([this](int row, int col)
                  { piecesPos[row][col].Draw(col * tileSize, row * tileSize); });
}

void Board::ChoosePiece()
{
    if (pieceSelection)
    {
        Vector2 pos = GetMousePosition();
        DrawRectangle(140, 140, 400, 200, GRAY);
        DrawText("Pick piece to change for pawn: ", 180, 160, 20, BLACK);
        int color = turns % 2 == 0 ? 1 : 0;
        Piece availablePieces[4] = {Piece(color, 1, 0, 0), Piece(color, 2, 0, 0), Piece(color, 3, 0, 0), Piece(color, 4, 0, 0)};
        for (int i = 0; i < 4; i++)
        {
            int px = 200 + i * 80;
            int py = 250;
            availablePieces[i].Draw(px, py);
            if (availablePieces[i].CheckCollision(pos.x, pos.y))
            {
                Rectangle borderRect = {(float)px - 4, (float)py - 20, (float)tileSize + 8, (float)tileSize + 20};
                DrawRectangleLinesEx(borderRect, 3, (availablePieces[i].CheckCollision(pos.x, pos.y) ? RED : BLACK));
                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    availablePieces[i].SetPosition(pawnX, pawnY);
                    piecesPos[pawnY][pawnX] = availablePieces[i];
                    pieceSelection = false;
                }
            }
        }
    }
}

void Board::DrawInfo()
{
    Piece infoPiece = Piece(turns % 2 == 0 ? 0 : 1, 0, 600, 20);
    infoPiece.Draw(600, 20);
    DrawText("Playing: ", 500, 40, 20, BLACK);
    if (gameOver != 0)
    {
        DrawText("Game Over!", 500, 200, 20, RED);
        DrawText((std::string(turns % 2 == 0 ? "White" : "Black") + " Wins!").c_str(), 500, 240, 20, RED);
    }
}

bool Board::checkWin()
{
    int kingColor = (turns % 2 == 0) ? 1 : 0;

    int kingRow = -1, kingCol = -1;
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            Piece &piece = piecesPos[row][col];
            if (!piece.IsEmpty() && piece.GetColor() == kingColor && piece.GetPiece()[1] == 5)
            {
                kingRow = row;
                kingCol = col;
                break;
            }
        }
        if (kingRow != -1)
            break;
    }

    if (kingRow == -1 || kingCol == -1)
        return false;

    int opponentColor = 1 - kingColor;
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            Piece &piece = piecesPos[row][col];
            if (!piece.IsEmpty() && piece.GetColor() == opponentColor)
            {
                std::vector<std::vector<int>> possibleMoves = piece.showPossibleMoves();
                for (const auto &move : possibleMoves)
                {
                    int newRow = row, newCol = col;
                    while (true)
                    {
                        newRow += move[1];
                        newCol += move[0];

                        if (newRow < 0 || newRow >= 8 || newCol < 0 || newCol >= 8)
                            break;

                        if (newRow == kingRow && newCol == kingCol)
                            return true;

                        if (!piecesPos[newRow][newCol].IsEmpty() || move[2] == 0)
                            break;
                    }
                }
            }
        }
    }

    std::vector<std::vector<int>> kingMoves = piecesPos[kingRow][kingCol].showPossibleMoves();
    for (const auto &move : kingMoves)
    {
        int newRow = kingRow + move[1];
        int newCol = kingCol + move[0];

        if (newRow < 0 || newRow >= 8 || newCol < 0 || newCol >= 8)
            continue;

        bool isSafe = true;
        for (int row = 0; row < 8; row++)
        {
            for (int col = 0; col < 8; col++)
            {
                Piece &piece = piecesPos[row][col];
                if (!piece.IsEmpty() && piece.GetColor() == opponentColor)
                {
                    std::vector<std::vector<int>> possibleMoves = piece.showPossibleMoves();
                    for (const auto &opponentMove : possibleMoves)
                    {
                        int attackRow = row, attackCol = col;
                        while (true)
                        {
                            attackRow += opponentMove[1];
                            attackCol += opponentMove[0];

                            if (attackRow < 0 || attackRow >= 8 || attackCol < 0 || attackCol >= 8)
                                break;

                            if (attackRow == newRow && attackCol == newCol)
                            {
                                isSafe = false;
                                break;
                            }

                            if (!piecesPos[attackRow][attackCol].IsEmpty() || opponentMove[2] == 0)
                                break;
                        }
                        if (!isSafe)
                            break;
                    }
                }
                if (!isSafe)
                    break;
            }
            if (!isSafe)
                break;
        }

        if (isSafe)
            return false;
    }

    return true;
}

void Board::GameLogic()
{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || pieceSelection)
        return;

    Vector2 pos = GetMousePosition();
    int row = static_cast<int>(pos.y / tileSize);
    int col = static_cast<int>(pos.x / tileSize);

    Piece &piece = piecesPos[row][col];

    if (gameOver != 0)
        return;

    if (!piece.IsEmpty() && piece.GetColor() == (turns % 2 == 0 ? 0 : 1))
    {
        clearMovesBoard();
        selectedPiece = piece;
        movesBoard[col][row] = 2;
        int *pieceInfo = piece.GetPiece();
        std::vector<std::vector<int>> possibleMoves = piece.showPossibleMoves();
        for (const auto &move : possibleMoves)
        {
            int y_move = move[1];
            int x_move = move[0];
            if (pieceInfo[0] == 0)
            {
                y_move = -y_move;
                x_move = -x_move;
            }
            int newRow = row + x_move;
            int newCol = col + y_move;
            if (move.size() == 4)
            {
                if (move[3] == 0)
                {
                    if (newRow < 0 || newRow > 7 || newCol < 0 || newCol > 7)
                        continue;
                    if (!piecesPos[newRow][newCol].IsEmpty())
                        continue;
                    movesBoard[newCol][newRow] = 1;
                }
                else if (move[3] == 1)
                {
                    int midRow = row + (x_move / 2);
                    int midCol = col + (y_move / 2);
                    if (piece.GetMoveCount() != 0)
                        continue;
                    if (newRow < 0 || newRow > 7 || newCol < 0 || newCol > 7)
                        continue;
                    if (!piecesPos[midRow][midCol].IsEmpty() || !piecesPos[newRow][newCol].IsEmpty())
                        continue;
                    movesBoard[newCol][newRow] = 1;
                }
                else if (move[3] == 2)
                {
                    if (newRow < 0 || newRow > 7 || newCol < 0 || newCol > 7)
                        continue;
                    if (!piecesPos[newRow][newCol].IsEmpty() && piecesPos[newRow][newCol].GetColor() != piece.GetColor())
                    {
                        movesBoard[newCol][newRow] = 1;
                    }
                }
                continue;
            }
            int slideRow = row;
            int slideCol = col;
            while (true)
            {
                slideRow += x_move;
                slideCol += y_move;
                if (slideRow < 0 || slideRow > 7 || slideCol < 0 || slideCol > 7)
                    break;
                if (!piecesPos[slideRow][slideCol].IsEmpty())
                {
                    if (piecesPos[slideRow][slideCol].GetColor() != piece.GetColor())
                    {
                        movesBoard[slideCol][slideRow] = 1;
                    }
                    break;
                }
                movesBoard[slideCol][slideRow] = 1;
                if (move[2] == 0)
                    break;
            }
        }
        delete[] pieceInfo;
        return;
    }

    if (!selectedPiece.IsEmpty() && movesBoard[col][row] == 1)
    {
        if (selectedPiece.GetType() == 0 && (row == 0 || row == 7))
        {
            pieceSelection = true;
            pawnX = col;
            pawnY = row;
        }
        piecesPos[selectedPiece.GetY()][selectedPiece.GetX()] = Piece();
        selectedPiece.SetPosition(col, row);
        piecesPos[row][col] = selectedPiece;
        clearMovesBoard();
        selectedPiece = Piece();
        turns += 1;
        gameOver = checkWin();
        piece.IncrementMoveCount();
        return;
    }

    if (!selectedPiece.IsEmpty())
    {
        clearMovesBoard();
        selectedPiece = Piece();
        return;
    }
}