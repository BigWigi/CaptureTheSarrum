//
// Created by bigwi on 07/12/2026.
//
//
// Created by bigwi on 07/12/2026.
//
#include <iostream>
#include <regex>
#include <vector>

using namespace std;

// Pieces
static constexpr string black_Pawn = "BP";
static constexpr string black_Knight = "BN";
static constexpr string black_Bishop = "BB";
static constexpr string black_Rook = "BR";
static constexpr string black_Queen = "BQ";
static constexpr string black_King = "BK";
static constexpr string white_Pawn = "WP";
static constexpr string white_Knight = "WN";
static constexpr string white_Bishop = "WB";
static constexpr string white_Rook = "WR";
static constexpr string white_Queen = "WQ";
static constexpr string white_King = "WK";
static constexpr char pawn = 'P';
static constexpr char knight = 'N';
static constexpr char bishop = 'B';
static constexpr char rook = 'R';
static constexpr char queen = 'Q';
static constexpr char king = 'K';
static constexpr int board_size = 8;

// populates the board with "default" setup
static vector <vector<string>> initialise_board ()
{
    vector <vector<string>> board(board_size, vector<string>(board_size));
    // format white space
    for (int i = 0; i < board_size; i++) {
        for (int j = 0; j < board_size; j++) {
            board[i][j] = "0";
        }
    }

    // set black pieces
    board[0][0] = black_Rook;
    board[0][1] = black_Knight;
    board[0][2] = black_Bishop;
    board[0][3] = black_Queen;
    board[0][4] = black_King;
    board[0][5] = black_Bishop;
    board[0][6] = black_Knight;
    board[0][7] = black_Rook;
    for (int i = 0; i < board_size; ++i)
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
    for (int i = 0; i < board_size; ++i)
        board[6][i] = white_Pawn;

    return board;
}

// row and column references from element number to chess notation
static char row_ref (const char row)
{
    array <char> row_ref_vector [8];
    array <char> row_ref_board [8];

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
    case 'a':
        return '0';
        break;
    case 'b':
        return '1';
        break;
    case 'c':
        return '2';
        break;
    case 'd':
        return '3';
        break;
    case 'e':
        return '4';
        break;
    case 'f':
        return '5';
        break;
    case 'g':
        return '6';
        break;
    case 'h':
        return '7';
        break;
    default:
        return '?';
        break;
    }
}

// Algebraic Notation Check
const regex san_pattern(R"((?:[KQRBN]?[a-h]?[1-8]?x?[a-h][1-8](?:=[QRBN])?)|(?:O-O-O?))(?:\+|\#)?)");
bool is_valid_san(const string& move) { return regex_match(move, san_pattern); }

// Grab player based on turn
static char get_player (int turn_num)
{
    return (turn_num % 2 > 0)? 'W' : 'B';
}

static string get_input ()
{
    string input {};
    bool valid = false;
    do
    {
        cout << "\n >> >> >> ";
        getline(cin, input);
        if (is_valid_san(input))
            valid = true;
        else cout << "  Nope";
    }   while (!valid);
    return input;
}

static string convert_from_input (string input)
{

    return output;
}

static bool play_game ()
{
    // declare states for game start
    vector <vector<string>> board(board_size, vector<string>(board_size));
    board = initialise_board();
    int turn_num = 1;


    // loop here
        char player = get_player(turn_num);
        string input = get_input();
        input = convert_from_input (input);

    // while ...
}

int main() {




    return 0;
}
