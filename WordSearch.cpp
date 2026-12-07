//
// Created by bigwi on 07/12/2026.
//
#include <iostream>
#include <regex>

using namespace std;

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

bool lookFor (const string& haystack, const string& needle)
{   // looks for a substring regardless of case
    auto it = search(haystack.begin(), haystack.end(), needle.begin(), needle.end(),
                     [](unsigned char ch1, unsigned char ch2)
                     {
                         return std::tolower(ch1) == std::tolower(ch2);
                     });
    return it != haystack.end();
}



int main() {
    logo();
    initialise_game();


    string haystack = "sel Intense";
    string needle = "sel";

    // if (lookFor(haystack, needle)) cout << "Found " << needle;
    //
    string move = haystack;
    string output {};
    if (lookFor(move, needle))
    {
        for (int i = 4; i < move.size(); i++)
            output.push_back(move.at(i));
        cout << "[" << output << "]" << endl;
    }

    vector <vector<string>> board(board_dimensions, vector<string>(board_dimensions));
    vector <string> moveHistoryVec {};
    vector <string> algNotVec {};

    logo();
    board = initialise_game();  // setup board
    do
    {
        const int pieceCountW = piece_count('W', board);    // count white pieces
        const int pieceCountB = piece_count('B', board);    // count black pieces
        const char player = (turn_number % 2 > 0)? 'W' : 'B';   // discern who's turn
        display_board(board, pieceCountB, pieceCountW);     // display board

        string move {};
        if (player == 'W')
        {
            move = select_piece();
            if (lookFor(move, "sel"))
            {
                move = move.erase((move.size() - 2));
                cout << move << endl;
            }
                display_board(board, pieceCountB, pieceCountW);
        }


            whites_turn(board);
        if (player == 'B')
            blacks_turn(board);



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
        for (const auto& piece : pieceVec)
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

    // cout << "\n\n";
    // for (const auto& moveData : moveHistoryVec)
    // {
    //     string algNot = alg_notation(moveData);
    //     cout << algNot << " ";
    // }
    return 0;
}