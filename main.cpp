#include <iostream>
#include <memory>
#include <thread>
#include <vector>
#include <fstream>

using namespace std;

// << To Do >>
//
// castling
// - both rook and king have to be in original position
// - king can't be in check
// - king can't move into check
//
// en passant "flanking"?
// -
//
// Give user option to selectively place pieces onto board.
// Give an option to exit game
// Skill trees and levelling up
// Add more options to menu
// Give user option to randomly place pieces onto board
// Add new piece that behaves like knight in chess
// Allow Sarrum and Gisgigir to castle (as with king and rook in chess)
// Allow the player to save the game
// Add taken pieces Counter
// Print if moving piece does not belong to current player
// << Remove the restriction of one tile on the Nabu >>
// Add a way to forfeit the game
// << Allow the Redum to perform an 'en passant' move >>
// Allow the user to undo a move
// << Change the Etlu to behave like a knight in chess >>
// create graphical effect of display. as well as showing switching orientation for who's turn it is (current always at the bottom with ^^^^^ to show direction
//
// The Board
//
//     -----------------------------------------
// 1   | BG | BE | BN | BM | BS | BN | BE | BG |
//     -----------------------------------------
// 2   | BR | BR | BR | BR | BR | BR | BR | BR |
//     -----------------------------------------
// 3   |    |    |    |    |    |    |    |    |
//     -----------------------------------------
// 4   |    |    |    |    |    |    |    |    |
//     -----------------------------------------
// 5   |    |    |    |    |    |    |    |    |
//     -----------------------------------------
// 6   |    |    |    |    |    |    |    |    |
//     -----------------------------------------
// 7   | WR | WR | WR | WR | WR | WR | WR | WR |
//     -----------------------------------------
// 8   | WG | WE | WN | WM | WS | WN | WE | WG |
//     -----------------------------------------
//
//       1    2    3    4    5    6    7    8
//
//
//     ┌────┬────┬────┬────┬────┬────┬────┬────┐
// 1   │ BG │ BE │ BN │ BM │ BS │ BN │ BE │ BG │
//     ├────┼────┼────┼────┼────┼────┼────┼────┤
// 2   │ BR │ BR │ BR │ BR │ BR │ BR │ BR │ BR │
//     ├────┼────┼────┼────┼────┼────┼────┼────┤
// 3   │    │    │    │    │    │    │    │    │
//     ├────┼────┼────┼────┼────┼────┼────┼────┤
// 4   │    │    │    │    │    │    │    │    │
//     ├────┼────┼────┼────┼────┼────┼────┼────┤
// 5   │    │    │    │    │    │    │    │    │
//     ├────┼────┼────┼────┼────┼────┼────┼────┤
// 6   │    │    │    │    │    │    │    │    │
//     ├────┼────┼────┼────┼────┼────┼────┼────┤
// 7   │ WR │ WR │ WR │ WR │ WR │ WR │ WR │ WR │
//     ├────┼────┼────┼────┼────┼────┼────┼────┤
// 8   │ WG │ WE │ WN │ WM │ WS │ WN │ WE │ WG │
//     └────┴────┴────┴────┴────┴────┴────┴────┘
//
//      1  2  3  4  5  6  7  8 <File

//Signatures
static void logo ();
static vector <vector<string>> initialise_game ();
static void display_board (const vector <vector<string>>& board, int pcB, int pcW);
static bool check_empty (const vector <vector<string>>& board, int row, int col);
static bool check_enemy_fire (const vector <vector<string>>& board, char player, int row, int col);
static bool check_friendly_fire (const vector <vector<string>>& board, char player, int row, int col);
static bool check_starting_rank (char player, int row);
static bool check_bounds (int row, int col);
static int get_step (char player);
static int get_step (int x, int destX);
static char row_ref (char row);
static char col_ref (char col);
static bool check_if_clear_path (const vector <vector<string>>& board, int row, int col, int destRow, int destCol);
static bool check_pawn_move (const vector <vector<string>>& board, char player, int row, int col, int destRow, int destCol, int itCount);
static bool check_rook_move (const vector <vector<string>>& board, char player, int row, int col, int destRow, int destCol, int itCount);
static bool check_knight_move (const vector <vector<string>>& board, char player, int row, int col, int destRow, int destCol, int itCount);
static bool check_bishop_move (const vector <vector<string>>& board, char player, int row, int col, int destRow, int destCol, int itCount);
static bool check_M_move (const vector <vector<string>>& board, char player, int row, int col, int destRow, int destCol, int itCount);
static bool check_king_move (const vector <vector<string>>& board, char player, int row, int col, int destRow, int destCol, int itCount);
static bool check_queen_move (const vector <vector<string>>& board, char player, int row, int col, int destRow, int destCol, int itCount);
// static bool check_future_checked (vector<vector<string>>& board, int row, int col, int destRow, int destCol);
static bool check_if_checked (const vector <string>& moveDataVec);
static int get_weight (const vector <vector<string>>& board, int destRow, int destCol);
static string save_valid_move (const vector <vector<string>>& board, int row, int col, int destRow, int destCol);
// static vector <string> grab_available_moves ( vector <vector<string>>& board, const vector <string>& pieceDataVec, char player);
static vector <string> grab_pieces (const vector <vector<string>>& board);
static vector <vector<string>> execute_move (vector <vector<string>> board, const string& moveData, int itCount);
static int piece_count (char player, const vector <vector<string>>& board);

// Globals
static int board_dimensions {8};
static int turn_number = 1;
static bool check_mate = false;

static int blackScore = 0;
static int whiteScore = 0;

// Movement Tracking
static bool hasBG1Moved = false;
static bool hasBG2Moved = false;
static bool hasWG1Moved = false;
static bool hasWG2Moved = false;
static bool hasBSMoved = false;
static bool hasWSMoved = false;

static string black_Pawn = "BP";
static string black_Knight = "BN";
static string black_Bishop = "BB";
static string black_Rook = "BR";
static string black_Queen = "BQ";
static string black_King = "BK";

static string white_Pawn = "WP";
static string white_Knight = "WN";
static string white_Bishop = "WB";
static string white_Rook = "WR";
static string white_Queen = "WQ";
static string white_King = "WK";

static char pawn = 'P';
static char knight = 'N';
static char bishop = 'B';
static char rook = 'R';
static char queen = 'Q';
static char king = 'K';

static void logo ()
{
    cout << "\n<<< ========== >>>";
    cout << "\n Capture the Sarum";
    cout << "\n     <<BgWg>>";
    cout << "\n<<< ========== >>>\n";
    cout << "\nWelcome and all that";
}

static vector <vector<string>> initialise_game ()
{
    vector <vector<string>> board(board_dimensions, vector<string>(board_dimensions));
    // format white space
    for (int i = 0; i < board_dimensions; i++) {
        for (int j = 0; j < board_dimensions; j++) {
            board[i][j] = "0";
        }
    }

    // set black pieces
    board[0][0] = black_Rook;
    board[0][1] = black_Knight;
    board[0][2] = black_Bishop;
    // board[0][3] = "BM"; // Marzaz Pani [M] (Royal Attendant)
    board[0][3] = black_Queen;
    board[0][4] = black_King;
    board[0][5] = black_Bishop;
    board[0][6] = black_Knight;
    board[0][7] = black_Rook;
    for (int i = 0; i < board_dimensions; ++i)
        board[1][i] = black_Pawn;

    //set white pieces
    board[7][0] = white_Rook;
    board[7][1] = white_Knight;
    board[7][2] = white_Bishop;
    board[7][3] = white_Queen;
    board[7][4] = white_King;
    board[7][5] = white_Bishop;
    board[7][6] = white_Knight;
    board[7][7] = white_Rook;
    for (int i = 0; i < board_dimensions; ++i)
        board[6][i] = white_Pawn;

    return board;
}

static void display_board (const vector <vector<string>>& board, const int pcB, const int pcW)
{
    for (int row = 0; row < board.size(); row++)
    {
        cout << "\n      -----------------------------------------";
        if (row == 0)
            cout << "   [Black Pieces]: " << pcB;
        const char oR = row_ref(row + 48);
        cout << "\n " << oR << "   ";
        for ( auto & col : board[row])
        {
            if (col == "0") cout << " |   ";
            else cout << " | " << col;
        }
        cout << " |";
        if (row == 0)
            cout << "   [White Pieces]: " << pcW;
    }
    cout << "\n      -----------------------------------------";
    cout << "\n        a    b    c    d    e    f    g    h";
}

static char get_player ()
{
    return (turn_number % 2 > 0)? 'W' : 'B';
}

static vector <string> grab_available_moves (const vector <vector<string>>& board, const vector <string>& pieceDataVec, const char player, int itCount)
{
    itCount++;

    vector <string> availableMoves {};
    availableMoves.clear();

    for (auto pieceData : pieceDataVec)
    {
        if (pieceData.find(player) != string::npos)
        {
            // Format:  [ 0  ][ 1  ][  2   ][  3  ]
            //          [rank][file][playecr][piece]
            const char piece = pieceData[3];
            const int col = pieceData[1] - 48;
            const int row = pieceData[0] - 48;
            string playerPiece;
            playerPiece.push_back(player);
            playerPiece.push_back(piece);

            if (playerPiece == black_Pawn)
            {
                if (check_pawn_move(board, player, row, col, row + 2, col, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row + 2, col));
                if (check_pawn_move(board, player, row, col, row + 1, col, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row + 1, col));
                if (check_pawn_move(board, player, row, col, row + 1, col - 1, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row + 1, col - 1));
                if (check_pawn_move(board, player, row, col, row + 1, col + 1, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row + 1, col + 1));
            }
            if (playerPiece == white_Pawn)
            {
                if (check_pawn_move(board, player, row, col, row - 2, col, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row - 2, col));
                if (check_pawn_move(board, player, row, col, row - 1, col, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row - 1, col));
                if (check_pawn_move(board, player, row, col, row - 1, col - 1, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row - 1, col - 1));
                if (check_pawn_move(board, player, row, col, row - 1, col + 1, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row - 1, col + 1));
            }
            if (piece == rook)
            {
                // up
                bool obstructed = false;
                int count = row - 1;
                while (!obstructed && check_bounds(count, col))
                {
                    if (check_friendly_fire(board, player, count, col))
                        obstructed = true;
                    if (check_enemy_fire(board, player, count, col))
                    {
                        if (check_rook_move(board, player, row, col, count, col, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, count, col));
                        obstructed = true;
                    }
                    if (check_empty(board, count, col))
                        if (check_rook_move(board, player, row, col, count, col, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, count, col));
                    count--;
                }

                // down
                obstructed = false;
                count = row + 1;
                while (!obstructed && check_bounds(count, col))
                {
                    if (check_friendly_fire(board, player, count, col))
                        obstructed = true;
                    else if (check_enemy_fire(board, player, count, col))
                    {
                        if (check_rook_move(board, player, row, col, count, col, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, count, col));
                        obstructed = true;
                    }
                    else if (check_empty(board, count, col))
                        if (check_rook_move(board, player, row, col, count, col, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, count, col));
                    count++;
                }

                // left
                obstructed = false;
                count = col - 1;
                while (!obstructed && check_bounds(row, count))
                {
                    if (check_friendly_fire(board, player, row, count))
                        obstructed = true;
                    if (check_enemy_fire(board, player, row, count))
                    {
                        if (check_rook_move(board, player, row, col, row, count, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, row, count));
                        obstructed = true;
                    }
                    if (check_empty(board, row, count))
                        if (check_rook_move(board, player, row, col, row, count, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, row, count));
                    count--;
                }

                // right
                obstructed = false;
                count = col + 1;
                while (!obstructed && check_bounds(row, count))
                {
                    if (check_friendly_fire(board, player, row, count))
                        obstructed = true;
                    if (check_enemy_fire(board, player, row, count))
                    {
                        if (check_rook_move(board, player, row, col, row, count, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, row, count));
                        obstructed = true;
                    }
                    if (check_empty(board, row, count))
                        if (check_rook_move(board, player, row, col, row, count, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, row, count));
                    count++;
                }
            }
            if (piece == knight)
            {
                if (check_knight_move(board, player, row, col, row + 2, col - 1, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row + 2, col - 1));
                if (check_knight_move(board, player, row, col, row + 2, col + 1, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row + 2, col + 1));

                if (check_knight_move(board, player, row, col, row - 2, col - 1, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row - 2, col - 1));
                if (check_knight_move(board, player, row, col, row - 2, col + 1, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row - 2, col + 1));

                if (check_knight_move(board, player, row, col, row - 1, col + 2, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row - 1, col + 2));
                if (check_knight_move(board, player, row, col, row + 1, col + 2, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row + 1, col + 2));

                if (check_knight_move(board, player, row, col, row - 1, col - 2, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row - 1, col - 2));
                if (check_knight_move(board, player, row, col, row + 1, col - 2, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row + 1, col - 2));
            }
            if (piece == bishop)
            {
                // up & left
                bool obstructed = false;
                int countR = row - 1;
                int countC = col - 1;
                while (!obstructed && check_bounds(countR, countC))
                {
                    if (check_friendly_fire(board, player, countR, countC))
                        obstructed = true;
                    if (check_enemy_fire(board, player, countR, countC))
                    {
                        if (check_bishop_move(board, player, row, col, countR, countC, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, countR, countC));
                        obstructed = true;
                    }
                    if (check_empty(board, countR, countC))
                        if (check_bishop_move(board, player, row, col, countR, countC, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, countR, countC));
                    countR--;
                    countC--;
                }

                // up & right
                obstructed = false;
                countR = row - 1;
                countC = col + 1;
                while (!obstructed && check_bounds(countR, countC))
                {
                    if (check_friendly_fire(board, player, countR, countC))
                        obstructed = true;
                    if (check_enemy_fire(board, player, countR, countC))
                    {
                        if (check_bishop_move(board, player, row, col, countR, countC, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, countR, countC));
                        obstructed = true;
                    }
                    if (check_empty(board, countR, countC))
                        if (check_bishop_move(board, player, row, col, countR, countC, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, countR, countC));
                    countR--;
                    countC++;
                }

                // down & left
                obstructed = false;
                countR = row + 1;
                countC = col - 1;
                while (!obstructed && check_bounds(countR, countC))
                {
                    if (check_friendly_fire(board, player, countR, countC))
                        obstructed = true;
                    if (check_enemy_fire(board, player, countR, countC))
                    {
                        if (check_bishop_move(board, player, row, col, countR, countC, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, countR, countC));
                        obstructed = true;
                    }
                    if (check_empty(board, countR, countC))
                        if (check_bishop_move(board, player, row, col, countR, countC, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, countR, countC));
                    countR++;
                    countC--;
                }

                // down & right
                obstructed = false;
                countR = row + 1;
                countC = col + 1;
                while (!obstructed && check_bounds(countR, countC))
                {
                    if (check_friendly_fire(board, player, countR, countC))
                        obstructed = true;
                    if (check_enemy_fire(board, player, countR, countC))
                    {
                        if (check_bishop_move(board, player, row, col, countR, countC, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, countR, countC));
                        obstructed = true;
                    }
                    if (check_empty(board, countR, countC))
                        if (check_bishop_move(board, player, row, col, countR, countC, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, countR, countC));
                    countR++;
                    countC++;
                }
            }
            if (piece == king)
            {
                if (check_king_move(board, player, row, col, row + 1, col + 1, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row + 1, col + 1));
                if (check_king_move(board, player, row, col, row - 1, col - 1, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row - 1, col - 1));
                if (check_king_move(board, player, row, col, row - 1, col + 1, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row - 1, col + 1));
                if (check_king_move(board, player, row, col, row + 1, col - 1, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row + 1, col - 1));
                if (check_king_move(board, player, row, col, row + 1, col, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row + 1, col));
                if (check_king_move(board, player, row, col, row - 1, col, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row - 1, col));
                if (check_king_move(board, player, row, col, row, col + 1, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row, col + 1));
                if (check_king_move(board, player, row, col, row, col - 1, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row, col - 1));

                if (check_king_move(board, player, row, col, row, col - 4, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row, col - 4));
                if (check_king_move(board, player, row, col, row, col + 3, itCount))
                    availableMoves.push_back(save_valid_move(board, row, col, row, col + 3));
            }
            if (piece == queen)
            {
                // up
                bool obstructed = false;
                int count = row - 1;
                while (!obstructed && check_bounds(count, col))
                {
                    if (check_friendly_fire(board, player, count, col))
                        obstructed = true;
                    if (check_enemy_fire(board, player, count, col))
                    {
                        if (check_queen_move(board, player, row, col, count, col, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, count, col));
                        obstructed = true;
                    }
                    if (check_empty(board, count, col))
                        if (check_queen_move(board, player, row, col, count, col, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, count, col));
                    count--;
                }

                // down
                obstructed = false;
                count = row + 1;
                while (!obstructed && check_bounds(count, col))
                {
                    if (check_friendly_fire(board, player, count, col))
                        obstructed = true;
                    else if (check_enemy_fire(board, player, count, col))
                    {
                        if (check_queen_move(board, player, row, col, count, col, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, count, col));
                        obstructed = true;
                    }
                    else if (check_empty(board, count, col))
                        if (check_queen_move(board, player, row, col, count, col, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, count, col));
                    count++;
                }

                // left
                obstructed = false;
                count = col - 1;
                while (!obstructed && check_bounds(row, count))
                {
                    if (check_friendly_fire(board, player, row, count))
                        obstructed = true;
                    if (check_enemy_fire(board, player, row, count))
                    {
                        if (check_queen_move(board, player, row, col, row, count, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, row, count));
                        obstructed = true;
                    }
                    if (check_empty(board, count, col))
                        if (check_queen_move(board, player, row, col, row, count, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, row, count));
                    count--;
                }

                // right
                obstructed = false;
                count = col + 1;
                while (!obstructed && check_bounds(row, count))
                {
                    if (check_friendly_fire(board, player, row, count))
                        obstructed = true;
                    if (check_enemy_fire(board, player, row, count))
                    {
                        if (check_queen_move(board, player, row, col, row, count, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, row, count));
                        obstructed = true;
                    }
                    if (check_empty(board, count, col))
                        if (check_queen_move(board, player, row, col, row, count, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, row, count));
                    count++;
                }

                // up & left
                obstructed = false;
                int countR = row - 1;
                int countC = col - 1;
                while (!obstructed && check_bounds(countR, countC))
                {
                    if (check_friendly_fire(board, player, countR, countC))
                        obstructed = true;
                    if (check_enemy_fire(board, player, countR, countC))
                    {
                        if (check_queen_move(board, player, row, col, countR, countC, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, countR, countC));
                        obstructed = true;
                    }
                    if (check_empty(board, countR, countC))
                        if (check_queen_move(board, player, row, col, countR, countC, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, countR, countC));
                    countR--;
                    countC--;
                }

                // up & right
                obstructed = false;
                countR = row - 1;
                countC = col + 1;
                while (!obstructed && check_bounds(countR, countC))
                {
                    if (check_friendly_fire(board, player, countR, countC))
                        obstructed = true;
                    if (check_enemy_fire(board, player, countR, countC))
                    {
                        if (check_queen_move(board, player, row, col, countR, countC, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, countR, countC));
                        obstructed = true;
                    }
                    if (check_empty(board, countR, countC))
                        if (check_queen_move(board, player, row, col, countR, countC, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, countR, countC));
                    countR--;
                    countC++;
                }

                // down & left
                obstructed = false;
                countR = row + 1;
                countC = col - 1;
                while (!obstructed && check_bounds(countR, countC))
                {
                    if (check_friendly_fire(board, player, countR, countC))
                        obstructed = true;
                    if (check_enemy_fire(board, player, countR, countC))
                    {
                        if (check_queen_move(board, player, row, col, countR, countC, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, countR, countC));
                        obstructed = true;
                    }
                    if (check_empty(board, countR, countC))
                        if (check_queen_move(board, player, row, col, countR, countC, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, countR, countC));
                    countR++;
                    countC--;
                }

                // down & right
                obstructed = false;
                countR = row + 1;
                countC = col + 1;
                while (!obstructed && check_bounds(countR, countC))
                {
                    if (check_friendly_fire(board, player, countR, countC))
                        obstructed = true;
                    if (check_enemy_fire(board, player, countR, countC))
                    {
                        if (check_queen_move(board, player, row, col, countR, countC, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, countR, countC));
                        obstructed = true;
                    }
                    if (check_empty(board, countR, countC))
                        if (check_queen_move(board, player, row, col, countR, countC, itCount))
                            availableMoves.push_back(save_valid_move(board, row, col, countR, countC));
                    countR++;
                    countC++;
                }

            }

            // Mazaz Pani
            // case 'M':
            //     {
            //         if (check_M_move(board, player, row, col, row + 1, col, itCount))
            //             availableMoves.push_back(save_valid_move(board, row, col, row + 1, col));
            //         if (check_M_move(board, player, row, col, row - 1, col, itCount))
            //             availableMoves.push_back(save_valid_move(board, row, col, row - 1, col));
            //         if (check_M_move(board, player, row, col, row, col + 1, itCount))
            //             availableMoves.push_back(save_valid_move(board, row, col, row, col + 1));
            //         if (check_M_move(board, player, row, col, row, col - 1, itCount))
            //             availableMoves.push_back(save_valid_move(board, row, col, row, col - 1));
            //     }   break;

        }
    }
    return availableMoves;
}

static bool in_future_checked (const vector<vector<string>>& board, const int row, const int col, const int destRow, const int destCol)
{
    vector <vector<string>> futureSight(board_dimensions, vector<string>(board_dimensions));
    vector <string> pieceDataVec {};
    vector <string> moveDataVecPlayer {};
    vector <string> moveDataVecEnemy {};

    futureSight = board;

    const string moveData = save_valid_move(futureSight, row, col, destRow, destCol);
    futureSight = execute_move(futureSight, moveData, 1);

    pieceDataVec.clear();
    moveDataVecPlayer.clear();
    moveDataVecEnemy.clear();

    const char player = (turn_number % 2 > 0)? 'B' : 'W';
    const char enemy = (turn_number % 2 > 0)? 'W' : 'B';

    // cout << "\nPlayer: " << player;
    // cout << "\nEnemy: " << enemy;
    // cout << "\nTurn: " << turn_number;

    pieceDataVec = grab_pieces(futureSight);      // get all piece location data in vector
    moveDataVecPlayer = grab_available_moves(futureSight, pieceDataVec, player, 1);     // grab all legal moves for this players turn
    moveDataVecEnemy = grab_available_moves(futureSight, pieceDataVec, enemy, 1);       // grab all legal moves for the enemy this turn

    // cout << "\n\nFuture Player Moves Prior Removal [" << moveDataVecPlayer.size() << "]: ";
    // for (const auto& data : moveDataVecPlayer) cout << data << " ";
    // cout << "\n\n" << moveData << " shows enemy moves[" << moveDataVecEnemy.size() << "]: ";
    // for (auto data : moveDataVecEnemy)
    // {
    //     if (data.at(7) == 'S') cout << "[" << data << "] ";
    //     else cout << data << " ";
    // }

    if (check_if_checked(moveDataVecEnemy))
    {
        // cout << "\n" << moveData << " will be in check";
        return true;
    }
    return false;
}

static bool check_empty (const vector <vector<string>>& board, const int row, const int col)
{
    if (board[row][col] == "0")
        return true;
    return false;
}

static bool check_enemy_fire (const vector <vector<string>>& board, const char player, const int row, const int col)
{
    if ((player == 'W' && board[row][col].at(0) == 'B') || (player == 'B' && board[row][col].at(0) == 'W'))
        return true;
    return false;
}

static bool check_friendly_fire (const vector <vector<string>>& board, const char player, const int row, const int col)
{
    if (board[row][col].at(0) == player)
        return true;
    return false;
}

static bool check_starting_rank (const char player, const int row)
{
    constexpr int black_starting_row {1};
    constexpr int white_starting_row {6};
    if (player == 'B' && row == black_starting_row)
        return true;
    if (player == 'W' && row == white_starting_row)
        return true;
    return false;
}

static bool check_bounds (const int row, const int col)
{
    if ((0 <= row && row < board_dimensions) && (0 <= col && col < board_dimensions))
        return true;
    return false;
}

static int get_step (const char player)
{
    int step {};
    if (player == 'B')
        step = 1;
    if (player == 'W')
        step = -1;
    return step;
}

static int get_step (const int x, const int destX)
{
    int step = (x < destX) ? 1 : -1;
    if (step == -1) step = (x > destX) ? - 1 : 0;
    return step;
}

static char row_ref (const char row)
{
    switch (row)
    {
    case '0':
        return '8';
        break;
    case '1':
        return '7';
        break;
    case '2':
        return '6';
        break;
    case '3':
        return '5';
        break;
    case '4':
        return '4';
        break;
    case '5':
        return '3';
        break;
    case '6':
        return '2';
        break;
    case '7':
        return '1';
        break;
    default:
        return '?';
        break;
    }
}

static char col_ref (const char col)
{
    switch (col)
    {
    case '0':
        return 'a';
        break;
    case '1':
        return 'b';
        break;
    case '2':
        return 'c';
        break;
    case '3':
        return 'd';
        break;
    case '4':
        return 'e';
        break;
    case '5':
        return 'f';
        break;
    case '6':
        return 'g';
        break;
    case '7':
        return 'h';
        break;
    default:
        return '?';
        break;
    }
}

static string alg_notation (const string& moveData)
{
    string data;
    // const char row = row_ref(moveData.at(0));
    // const char col = col_ref(moveData.at(1));
    const char player = moveData.at(2);
    const char piece = moveData.at(3);
    const char destRow = row_ref(moveData.at(4));
    const char destCol = col_ref(moveData.at(5));
    // data.push_back(row);
    // data.push_back(col);
    if (piece != pawn) data.push_back(piece);
    data.push_back(destCol);
    data.push_back(destRow);
    return data;
}

static bool check_if_clear_path (const vector <vector<string>>& board, const int row, const int col, const int destRow, const int destCol)
{
    bool obstructed = false;
     const int stepR = get_step(row, destRow);   // check row polarity
     const int stepC = get_step(col, destCol);   // check col polarity
    int countR = row + stepR;
    int countC = col + stepC;
    bool hitTarget = false;
    while (!hitTarget && !obstructed && check_bounds(countR, countC))
    {
        if (countR == destRow && countC == destCol)
            hitTarget = true;
        if (!check_empty(board, countR, countC))       // check if obstructed
            obstructed = true;
        countR += stepR;
        countC += stepC;
    }
    return !obstructed;
}

// [1] ~ Pawn
// - Can move forward one square at a time, if the square directly in front is empty.
// - If a diagonal square contains an opponent's piece, the Redum can move into that square and will capture the piece.
// - If it reaches the back rank, it is promoted into a Kashshaptu.
//      - Check if promotion available.
//      - Add En-pas
//      - Add score weights for each move
//          - +Promote
//          - +Take
//          - +Sprint
//          - +Guard

static bool check_pawn_move (const vector<vector<string>>& board, const char player, const int row, const int col, const int destRow, const int destCol, int itCount)
{
    const int step = get_step(player);
    const int stepCol = get_step(col, destCol);
    if (check_bounds(destRow, destCol))
    {
        // advance
        if (col == destCol && (row + step == destRow) && check_empty(board, destRow, destCol))
        {
            if (itCount > 1 || get_player() != player) return true;
            if (get_player() == player)
            {
                const bool legal = !in_future_checked(board, row, col, destRow, destCol);
                if (legal) { return true; }
                if (!legal)
                {
                    const string moveData = to_string(row) + to_string(col) + board[row][col] + to_string(destRow) + to_string(destCol);
                    // cout << "\n" << moveData << " not saved";
                }
            }
        }

        // sprint
        if (check_starting_rank(player, row) && col == destCol && (row + (step * 2) == destRow) && check_if_clear_path(board,row, col, destRow, destCol) && check_empty(board, destRow, destCol))
        {
            if (itCount > 1 || get_player() != player) return true;
            if (get_player() == player)
            {
                const bool legal = !in_future_checked(board, row, col, destRow, destCol);
                const string moveData = to_string(row) + to_string(col) + board[row][col] + to_string(destRow) + to_string(destCol);
                if (legal) { return true; }
                // if (!legal) { cout << "\n" << moveData << " not saved"; }
            }
        }

        // take
        if (stepCol != 0 && (col + stepCol == destCol) && (row + step == destRow) && check_enemy_fire(board, player, destRow, destCol))
        {
            if (itCount > 1 || get_player() != player) return true;
            if (get_player() == player)
            {
                const bool legal = !in_future_checked(board, row, col, destRow, destCol);
                const string moveData = to_string(row) + to_string(col) + board[row][col] + to_string(destRow) + to_string(destCol);
                if (legal) { return true; }
                // if (!legal) { cout << "\n" << moveData << " not saved"; }
            }
        }

        // check promotion
        if ((destRow == 0 || destRow == board_dimensions - 1) && (col == destCol) && (row + step  == destRow) && !check_friendly_fire(board, player, destRow, destCol))
        {
            if (itCount > 1 || get_player() != player) return true;
            if (get_player() == player)
            {
                const bool legal = !in_future_checked(board, row, col, destRow, destCol);
                const string moveData = to_string(row) + to_string(col) + board[row][col] + to_string(destRow) + to_string(destCol);
                if (legal) { return true; }
                if (!legal) { cout << "\n" << moveData << " not saved"; }
            }
        }

    }
    return false;
}

// [5] ~ Rook
//  - Can move any number of squares, at a time, in either a vertical or horizontal direction.
//  - Cannot jump over pieces.

static bool check_rook_move (const vector<vector<string>>& board, const char player, const int row, const int col, const int destRow, const int destCol, int itCount)
{
    if (check_bounds(destRow, destCol) && check_if_clear_path(board, row, col, destRow, destCol) && !check_friendly_fire(board, player, destRow, destCol))
    {
        if (itCount > 1 || get_player() != player) return true;
        if (get_player() == player)
        {
            const bool legal = !in_future_checked(board, row, col, destRow, destCol);
            const string moveData = to_string(row) + to_string(col) + board[row][col] + to_string(destRow) + to_string(destCol);
            if (legal) { return true; }
            // if (!legal) { cout << "\n" << moveData << " not saved"; }
        }
    }
    return false;
}

// [3] ~ Knight
// - L shaped jump [+/-2 +/-1]. Can jump over pieces.

static bool check_knight_move (const vector<vector<string>>& board, const char player, const int row, const int col, const int destRow, const int destCol, int itCount)
{
    int stepR = 0;
    int stepC = 0;
    const int rDiff = (row - destRow) % 2;
    const int cDiff = (col - destCol) % 2;
    if (rDiff > cDiff)
    {
        stepR = get_step(row, destRow) * 2;
        stepC = get_step(col, destCol);
    }
    else if (rDiff < cDiff)
    {
        stepR = get_step(row, destRow);
        stepC = get_step(col, destCol) * 2;
    }

    if (check_bounds(destRow, destCol))
    {
        if (col + stepC == destCol && row + stepR == destRow && !check_friendly_fire(board, player, destRow, destCol))
        {
            if (itCount > 1 || get_player() != player) return true;
            if (get_player() == player)
            {
                const bool legal = !in_future_checked(board, row, col, destRow, destCol);
                const string moveData = to_string(row) + to_string(col) + board[row][col] + to_string(destRow) + to_string(destCol);
                if (legal) { return true; }
                // if (!legal) { cout << "\n" << moveData << " not saved"; }
            }
        }
    }
    return false;
}

// [2] ~ Bishop
// - Can move any number of squares at a time along a diagonal.

static bool check_bishop_move (const vector<vector<string>>& board, const char player, const int row, const int col, const int destRow, const int destCol, int itCount)
{
    if (check_bounds(destRow, destCol) && check_if_clear_path(board, row, col, destRow, destCol) && !check_friendly_fire(board, player, destRow, destCol))
    {
        if (itCount > 1 || get_player() != player) return true;
        if (get_player() == player)
        {
            const bool legal = !in_future_checked(board, row, col, destRow, destCol);
            const string moveData = to_string(row) + to_string(col) + board[row][col] + to_string(destRow) + to_string(destCol);
            if (legal) { return true; }
            // if (!legal) { cout << "\n" << moveData << " not saved"; }
        }
    }
    return false;
}

// Marzaz Pani [M] (Royal Attendant) [2] ~ Bad Rook
// -  Can move one square at a time either vertically or horizontally.

static bool check_M_move (const vector <vector<string>>& board, const char player, const int row, const int col, const int destRow, const int destCol, int itCount)
{
    const int step = get_step(col, destCol);
    if (check_bounds(destRow, destCol))
    {
        if (col == destCol && (row + step == destRow) && !check_friendly_fire(board, player, destRow, destCol))
        {
            if (itCount > 1 || get_player() != player) return true;
            if (get_player() == player)
            {
                const bool legal = !in_future_checked(board, row, col, destRow, destCol);
                const string moveData = to_string(row) + to_string(col) + board[row][col] + to_string(destRow) + to_string(destCol);
                if (legal) { return true; }
                // if (!legal) { cout << "\n" << moveData << " not saved"; }
            }
        }
        if (row == destRow && (col + step == destCol) && !check_friendly_fire(board, player, destRow, destCol))
        {
            if (itCount > 1 || get_player() != player) return true;
            if (get_player() == player)
            {
                const bool legal = !in_future_checked(board, row, col, destRow, destCol);
                const string moveData = to_string(row) + to_string(col) + board[row][col] + to_string(destRow) + to_string(destCol);
                if (legal) { return true; }
                // if (!legal) { cout << "\n" << moveData << " not saved"; }
            }
        }
    }
    return false;
}

// [1000] ~ King
// - Can move one square at a time in any direction.

static bool check_king_move (const vector <vector<string>>& board, const char player, const int row, const int col, const int destRow, const int destCol, int itCount)
{
    itCount++;
    const int stepRow = get_step(row, destRow);
    const int stepCol = get_step(col, destCol);
    if (check_bounds(destRow, destCol))
    {
        if ((row + stepRow == destRow) && (col + stepCol == destCol) && !check_friendly_fire(board, player, destRow, destCol))
        {
            if (itCount > 1 || get_player() != player) return true;
            if (get_player() == player)
            {
                const bool legal = !in_future_checked(board, row, col, destRow, destCol);
                const string moveData = to_string(row) + to_string(col) + board[row][col] + to_string(destRow) + to_string(destCol);
                if (legal) { return true; }
                // if (!legal) { cout << "\n" << moveData << " not saved"; }
            }
        }

        // castling
        if (board[row][col].at(0) == 'B')
        {
            if (!hasBSMoved)    // check it's original
                if (check_friendly_fire(board, player, destRow, destCol))
                    if (board[destRow][destCol].at(1) == rook)   // check it targets a friendly rook
                        if (check_if_clear_path(board, row, col, destRow, destCol))     // if coast is clear
                        {
                            if ((destCol == 0 && !hasBG1Moved))     // check g is original
                            {
                                if (itCount > 1 || get_player() != player) return true;
                                if (get_player() == player)
                                {
                                    const bool legal = !in_future_checked(board, row, col, destRow, destCol);
                                    const string moveData = to_string(row) + to_string(col) + board[row][col] + to_string(destRow) + to_string(destCol);
                                    if (legal) { return true; }
                                    // if (!legal) { cout << "\n" << moveData << " not saved"; }
                                }
                            }
                            if ((destCol == 7 && !hasBG2Moved))     // check g is original
                            {
                                if (itCount > 1 || get_player() != player) return true;
                                if (get_player() == player)
                                {
                                    const bool legal = !in_future_checked(board, row, col, destRow, destCol);
                                    const string moveData = to_string(row) + to_string(col) + board[row][col] + to_string(destRow) + to_string(destCol);
                                    if (legal) { return true; }
                                    // if (!legal) { cout << "\n" << moveData << " not saved"; }
                                }
                            }
                        }
        }
        if (board[row][col].at(0) == 'W')
        {
            if (!hasWSMoved)    // check it's original
                if (check_friendly_fire(board, player, destRow, destCol))
                    if (board[destRow][destCol].at(1) == rook)   // check it targets a friendly rook
                        if (check_if_clear_path(board, row, col, destRow, destCol))     // if coast is clear
                        {
                            if ((destCol == 0 && !hasWG1Moved))     // check g is original
                            {
                                if (itCount > 1 || get_player() != player) return true;
                                const bool legal = !in_future_checked(board, row, col, destRow, destCol);
                                const string moveData = to_string(row) + to_string(col) + board[row][col] + to_string(destRow) + to_string(destCol);
                                if (legal) { return true; }
                                // if (!legal) { cout << "\n" << moveData << " not saved"; }
                            }
                            if ((destCol == 7 && !hasWG2Moved))     // check g is original
                            {
                                if (itCount > 1 || get_player() != player) return true;
                                const bool legal = !in_future_checked(board, row, col, destRow, destCol);
                                const string moveData = to_string(row) + to_string(col) + board[row][col] + to_string(destRow) + to_string(destCol);
                                if (legal) { return true; }
                                // if (!legal) { cout << "\n" << moveData << " not saved"; }
                            }
                        }
        }
    }
    return false;
}

// [9] ~ Queen
// - Can move any number of squares in any direction

static bool check_queen_move (const vector <vector<string>>& board, const char player, const int row, const int col, const int destRow, const int destCol, int itCount)
{
    if (check_bounds(destRow, destCol) && check_if_clear_path(board, row, col, destRow, destCol) && !check_friendly_fire(board, player, destRow, destCol))
    {
        if (itCount > 1 || get_player() != player) return true;
        if (get_player() == player)
        {
            const bool legal = !in_future_checked(board, row, col, destRow, destCol);
            const string moveData = to_string(row) + to_string(col) + board[row][col] + to_string(destRow) + to_string(destCol);
            if (legal) { return true; }
            // if (!legal) { cout << "\n" << moveData << " not saved"; }
        }
    }
    return false;
}

static bool check_if_checked (const vector <string>& moveDataVec)
{
    for (auto& moveData : moveDataVec)
        if (moveData.at(7) == king)
            return true;
    return false;
}

static int get_weight (const vector <vector<string>>& board, const int destRow, const int destCol)
{
    static int pawnWeight = 1;    // Pawn
    static int knightWeight = 3;    // Knight
    static int bishopWeight = 3;    // Bishop
    // static int weightM = 2;    // Bad Rook
    static int rookWeight = 5;    // Rook
    static int kingWeight = 100;  // King
    static int queenWeight = 9;    // Queen
    static int castlingWeight = 7;
    char piece {};
    if (board[destRow][destCol] != "0")
        piece = board[destRow][destCol].at(1);
    if (piece == pawn) return pawnWeight;
    if (piece == knight) return knightWeight;
    if (piece == bishop) return bishopWeight;
    if (piece == rook) return rookWeight;
    if (piece == king) return kingWeight;
    if (piece == queen) return queenWeight;
    return 0;
}

static string save_valid_move (const vector <vector<string>>& board, const int row, const int col, const int destRow, const int destCol)
{
     const int weight = get_weight(board, destRow, destCol);
     string moveData = to_string(row) + to_string(col) + board[row][col]
                          + to_string(destRow) + to_string(destCol) + board[destRow][destCol]
                          + ':' + to_string(weight);
    return moveData;
}

static vector <string> grab_pieces (const vector <vector<string>>& board)
{
    // save pieces in format [rank][file][player][piece] to pieceDataVec
    vector <string> pieceDataVec {};
    pieceDataVec.clear();
    for (int row = 0; row < board.size(); row++)
        for (int col = 0; col < board[row].size(); col++)
            if (board[row][col] != "0")
                {
                    string pieceData = to_string(row) + to_string(col) + board[row][col];
                    pieceDataVec.push_back(pieceData);
                }
    return pieceDataVec;
}

static vector <vector<string>> execute_move (vector <vector<string>> board, const string& moveData, const int itCount)
{
    int row {0};
    int col {0};
    int destRow {0};
    int destCol {0};
    string piece {};

    row = moveData.at(0) - 48;
    col = moveData.at(1) - 48;
    destRow = moveData.at(4) - 48;
    destCol = moveData.at(5) - 48;

    piece = board[row][col];

    if (board[destRow][destCol] != "0" && itCount == 0)
    {
        // cout << endl << destRow << " " << destCol << " " << get_weight(board, destRow, destCol);
        if (piece.at(0) == 'B')
            blackScore += get_weight(board, destRow, destCol);
        if (piece.at(0) == 'W')
            whiteScore += get_weight(board, destRow, destCol);
    }

    if (piece == black_King && !hasBSMoved)
        hasBSMoved = true;
    if (piece == white_King && !hasWSMoved)
        hasWSMoved = true;
    if (piece == black_Rook && (!hasBG1Moved || !hasBG2Moved))
    {
        if (col == 0)
            hasBG1Moved = true;
        if (col == 7)
            hasBG2Moved = true;
    }
    if (piece == white_Rook && (!hasWG1Moved || !hasWG2Moved))
    {
        if (col == 0)
            hasWG1Moved = true;
        if (col == 7)
            hasWG2Moved = true;
    }

    // R Promotion
    if (piece == black_Pawn && destRow == 7)
    {
        board[destRow][destCol] = black_Queen;
        board[row][col] = '0';
    }
    else if (piece == white_Pawn && destRow == 0)
    {
        board[destRow][destCol] = white_Queen;
        board[row][col] = '0';
    }

    // Castling
    else if (piece.at(1) == king && board[destRow][destCol].find(rook) && piece.at(0) == board[destRow][destCol].at(0))
    {
        // cout << "\nCastling!\n";
        const int step = get_step(col, destCol);

        board[row][col + (step * 2)] = to_string(piece.at(0)) + king;
        board[row][col + step] = to_string(piece.at(0)) + rook;

        board[row][col] = '0';
        board[destRow][destCol] = '0';
    }

    // Normal
    else
    {
        board[destRow][destCol] = piece;
        board[row][col] = '0';
    }

    return board;
}

static int piece_count (const char player, const vector <vector<string>>& board)
{
    int pieceCount = 0;
    for (auto& row : board)
        for (const string& piece : row)
            if (piece.at(0) == player) pieceCount++;
    return pieceCount;
}

static void write_to_file (const vector<vector<string>>& board)
{
    ofstream outFile("board.txt");
    if (outFile.is_open()) {
        for (const auto& row: board)
        {
            for (const auto& piece : row)
            {
                outFile << "[" << piece << "]";
            }   outFile << endl;
        }
        outFile.close();
    }
}

// static vector <string> populate_bias (const vector <vector<string>>& board, const vector <string>& moveDataVec)
// {
//     vector <string> biasVec {};
//     for (auto moveData : moveDataVec)
//     {
//         const int row = moveData.at(4) - 48;
//         const int col = moveData.at(5) - 48;
//         const int weight = get_weight(board, row, col) * 2;
//         for (int i = 0; i < weight; i++)
//             biasVec.push_back(moveData);
//     }
//     return biasVec;
// }

int main()
{
    vector <vector<string>> board(board_dimensions, vector<string>(board_dimensions));
    vector <string> pieceDataVec {};
    vector <string> moveDataVecPlayer {};
    vector <string> moveDataVecEnemy {};
    vector <string> moveHistoryVec {};
    vector <string> algNotVec {};

    logo();
    board = initialise_game();  // setup board
    write_to_file(board);
    do
    {
        pieceDataVec.clear();
        moveDataVecPlayer.clear();
        moveDataVecEnemy.clear();

        const int pieceCountB = piece_count('B', board);    // count black pieces
        const int pieceCountW = piece_count('W', board);    // count white pieces
        display_board(board, pieceCountB, pieceCountW);     // display board

        const char player = (turn_number % 2 > 0)? 'W' : 'B';    // black's turn
        const char enemy = (turn_number % 2 > 0)? 'B' : 'W';

        pieceDataVec = grab_pieces(board);      // get all piece location data in vector

        moveDataVecPlayer = grab_available_moves(board, pieceDataVec, player, 0);     // grab all legal moves for this players turn
        moveDataVecEnemy = grab_available_moves(board, pieceDataVec, enemy, 0);       // grab all legal moves for the enemy this turn

        // cout << "\n\nPre Removal: ";
        // for (const auto& data : moveDataVecPlayer) cout << data << " ";
        // cout << "\n\nEnemy Moves: ";
        // for (auto data : moveDataVecEnemy)
        // {
        //     if (data.at(7) == 'S') cout << "[" << data << "] ";
        //     else cout << data << " ";
        // }

        if (check_if_checked(moveDataVecEnemy))
        {
            // cout << "\nIn Check";
            bool nonRemoved = true;
            do
            {
                nonRemoved = true;
                for (int i = 0; i < moveDataVecPlayer.size(); i++)
                {
                    string moveData = moveDataVecPlayer[i];
                    const int row = moveData.at(0) - 48;
                    const int col = moveData.at(1) - 48;
                    const int destRow = moveData.at(4) - 48;
                    const int destCol = moveData.at(5) - 48;
                    if (in_future_checked(board, row, col, destRow, destCol))
                    {
                        moveDataVecPlayer.erase(moveDataVecPlayer.begin() + i);
                        // cout << "\n" << moveData << " Removed";
                        nonRemoved = false;
                    }
                }
            } while (!nonRemoved);
        }

        // cout << "\n\nPlayer moves: ";
        // for (auto& moveData : moveDataVecPlayer) cout << moveData << " ";

        // vector <string> biasVec {};
        // if (!moveDataVecPlayer.empty())
        //     biasVec = populate_bias(board, moveDataVecPlayer);
        // else


        bool hasBS = false;
        bool hasWS = false;
        for (const auto& piece : pieceDataVec)
        {
            if (piece.find(black_King) != string::npos) hasBS = true;
            if (piece.find(white_King) != string::npos) hasWS = true;
        }

        if (!hasBS)
        {
            cout << "\nWhite Wins!";
            check_mate = true;
        }

        if (!hasWS)
        {
            cout << "\nBlack Wins!";
            check_mate = true;
        }

        if (moveDataVecPlayer.empty())
        {
            if (player == 'B')
                cout << "\nWhite Wins!";
            if (player == 'W')
                cout << "\nBlack Wins!";
            check_mate = true;
        }

        if (!check_mate)
        {
            if (player == 'B')
                cout << "\n[Black][" << blackScore << "] Turn: " << turn_number;
            if (player == 'W')
                cout << "\n[White][" << whiteScore << "] Turn: " << turn_number;

            srand(time(nullptr));
            int picker = rand() % (moveDataVecPlayer.size());
            string& moveData = moveDataVecPlayer[picker];

            if (player == 'B')
                cout << "\n[Black] Move: ";
            if (player == 'W')
                cout << "\n[White] Move: ";
            cout << moveData;
            moveHistoryVec.push_back(moveData);

            board = execute_move(board, moveData, 0);

        }

        turn_number++;
    }
    while (!check_mate);
    // while (turn_number < 2);

    cout << "\n\n";
    for (const auto& moveData : moveHistoryVec)
    {
        string algNot = alg_notation(moveData);
        cout << algNot << " ";
    }
    return 0;
}
