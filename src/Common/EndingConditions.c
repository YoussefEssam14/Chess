


#include <stdbool.h>
#include "../include/GameDefinitions.h"
#include "../include/MovingLogic.h"
#include "../include/EndingConditions.h"
#define FIFTY_MOVE_THRESHOLD 100




/**
 * @brief Finds the board coordinates of the king for the specified color.
 * @param game Pointer to the current Game state.
 * @param color The color of the king to locate.
 * @return Position of the king, or (-1, -1) if not found.
 */
Position findKingPosition(Game *game, Color color)
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            Piece p = game->board[i][j];
            if (p.type == KING && p.color == color)
                return (Position){ .x = i, .y = j };
        }
    }
    return (Position){ .x = -1, .y = -1 }; // Should never happen
}

/**
 * @brief Checks whether the current player's king is under attack.
 * @param game Pointer to the current Game state.
 * @return true if the current player's king is in check, false otherwise.
 */
bool inCheck(Game *game)
{
    Color kingColor = game->currentPlayer;
    Position kingPos = findKingPosition(game, kingColor);

    return isSquareAttacked(game, kingPos); //must answer ONE question only: Is the king's square currently attacked by any enemy piece? Only geometrically
    //It doesn't matter wheter the attack leave the other king in check or not
}
/**
 * @brief Checks whether the current player is in checkmate.
 * @param game Pointer to the current Game state.
 * @return true if the current player has no legal moves to escape check, false otherwise.
 */
bool inCheckMate(Game *game)
{
    if (!inCheck(game))
        return false;

    Color color = game->currentPlayer;

    // Try every possible move for the current player
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            Piece piece = game->board[i][j];
            if (piece.type == EMPTY || piece.color != color)
                continue;

            Position from = { .x = i, .y = j };

            for (int x = 0; x < BOARD_SIZE; x++)
            {
                for (int y = 0; y < BOARD_SIZE; y++)
                {
                    Position to = { .x = x, .y = y };
                    Move mv = { .initial = from, .final = to };

                    //For early exit
                    if(game->board[to.x][to.y].color == game->currentPlayer)continue;

                    // Only consider legal moves and king safety
                    if (!isValidMove(game, mv))
                        continue;
                    else
                        return false;
                }
            }
        }
    }

    return true; // No legal moves to escape check  -----> checkmate
}
/**
 * @brief Evaluates the board and returns the current GameStatus.
 * @param game Pointer to the current Game state.
 * @return The computed GameStatus (CHECKMATE, STALEMATE, draw variants, CHECK, or PLAYING).
 */
GameStatus computeGameStatus(Game *game)
{
    if (inCheckMate(game)) return CHECKMATE;
    if (isStalemate(game)) return STALEMATE;
    if(isDeadPosition(game))return DRAW_INSUFFICIENT_MATERIAL;
    if(fiftyMovesRule(game)) return DRAW_FIFTY_MOVE;
    if(isThreeFoldReptition(game))return DRAW_THREEFOLD_REPTITION;
    return inCheck(game) ? CHECK : PLAYING;
}


/**
 * @brief Checks whether the current player is in stalemate.
 * @param game Pointer to the current Game state.
 * @return true if the player is not in check and has no legal moves, false otherwise.
 */
bool isStalemate(Game *game)
{
    if (inCheck(game)) // If in check, cannot be stalemate
        return false;

    Color color = game->currentPlayer;

    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            Piece piece = game->board[i][j];
            if (piece.type == EMPTY || piece.color != color)
                continue;

            Position from = { .x = i, .y = j };

            for (int x = 0; x < BOARD_SIZE; x++)
            {
                for (int y = 0; y < BOARD_SIZE; y++)
                {
                    Position to = { .x = x, .y = y };
                    Move mv = { .initial = from, .final = to };

                    if (!canPieceMoveTo(game, piece,mv))
                        continue;

                    // If any legal move exists --> not stalemate
                    if (!simulateMoveAndShowIfInCheck(*game, mv))
                        return false;
                }
            }
        }
    }

    return true; // No legal moves and king is not in check  -----> stalemate
}
/**
 * @brief Checks whether the fifty-move draw threshold has been reached.
 * @param game Pointer to the current Game state.
 * @return true if halfMoveClock meets or exceeds FIFTY_MOVE_THRESHOLD, false otherwise.
 */
bool fiftyMovesRule(Game *game)
{
    if(game->halfMoveClock >= FIFTY_MOVE_THRESHOLD)
    {
        game->status = DRAW_FIFTY_MOVE;
        return true;
    }
    return false;

}
/**
 * @brief Returns the light or dark color of a board square.
 * @param row Row index (0-7).
 * @param col Column index (0-7).
 * @return WHITE for light squares, BLACK for dark squares.
 */
Color getSquareColor(int row,int col)
{
    return ((row+col) %2 == 0 )? WHITE:BLACK;
}
/**
 * @brief Checks whether the remaining material is insufficient to force checkmate.
 * @param game Pointer to the current Game state.
 * @return true if the position is a material draw, false otherwise.
 */
bool isDeadPosition(Game *game)
{
    short int knightW = 0, knightB = 0, bishopW = 0, bishopB = 0;
    short int whiteBishopOnWhiteSquares = 0, whiteBishopOnBlackSquares = 0;
    short int blackBishopOnWhiteSquares = 0, blackBishopOnBlackSquares = 0;
    
    for(int i = 0; i < BOARD_SIZE; i++)
    {
        for(int j = 0; j < BOARD_SIZE; j++)
        {
            Piece p = game->board[i][j];
            if(p.type == PAWN || p.type == QUEEN || p.type == ROOK)
                return false; // Sufficient material
            else if(p.type == KNIGHT)
            {
                if(p.color == WHITE)
                    knightW++;
                else
                    knightB++;
            }
            else if(p.type == BISHOP)
            {
                if(getSquareColor(i,j) == WHITE && p.color == WHITE)
                {
                    bishopW++;
                    whiteBishopOnWhiteSquares++;
                }
                else if(getSquareColor(i,j) == WHITE && p.color == BLACK)
                {
                    bishopB++;
                    blackBishopOnWhiteSquares++;
                }
                else if(getSquareColor(i,j) == BLACK && p.color == WHITE)
                {
                    bishopW++;
                    whiteBishopOnBlackSquares++;
                }
                else
                {
                    bishopB++;
                    blackBishopOnBlackSquares++;
                }
            }
        }
    }
    
    short int totalKnights = knightW + knightB;
    short int totalBishops = bishopW + bishopB;
    short int totalMinorPieces = totalBishops + totalKnights;
    
    // 1. King vs King
    if(totalMinorPieces == 0)
        return true;
    
    // 2. (King + Bishop) vs King
    if(totalBishops == 1 && totalKnights == 0)
        return true;
    
    // 3. (King + Knight) vs King
    if(totalKnights == 1 && totalBishops == 0)
        return true;
    
    // 4. (King + Bishop) vs (King + Bishop) (same colored squares)
    //  both bishops on same color squares
    if(totalBishops == 2 && totalKnights == 0 && bishopW == 1 && bishopB == 1)
    {
        if((whiteBishopOnWhiteSquares == 1 && blackBishopOnWhiteSquares == 1) || 
        (whiteBishopOnBlackSquares == 1 && blackBishopOnBlackSquares == 1))
            return true;
    }
    

    
    // 5. (King + Knight + Knight) vs King
    if(totalKnights == 2 && totalBishops == 0)
    {
        if((knightB == 2 && knightW == 0) || (knightW == 2 && knightB == 0))
            return true;
    }
    
    // 6. (King + Bishop(s)) vs (King + Bishop(s)) (all same color)
    if(totalBishops >= 2 && totalKnights == 0)
    {
        if((totalBishops == whiteBishopOnWhiteSquares + blackBishopOnWhiteSquares) || 
           (totalBishops == whiteBishopOnBlackSquares + blackBishopOnBlackSquares))
            return true;
    }
    

    
    return false;
}
/**
 * @brief Checks whether the current position has occurred at least three times.
 * @param game Pointer to the current Game state.
 * @return true if threefold repetition is detected, false otherwise.
 */
bool isThreeFoldReptition(Game *game){
    int counter = 0;
    for(int i = 0 ; i  <game->hashCount ; i++){
        if(game->hashHistory[i] == game->currentHash){
            counter++;
        }
        if(counter>=3)
            return true;
    }
    return (counter>=3);
}