//
// Created by BigWigi on 07/12/2026.
//
#include <iostream>
#include <thread>

using namespace std;

static void start_game () {

}

static int my_chess_main() {
    cout << "\n\nWelcome to TextChess-ish!";
    cout << "\n<<BgWg_Games>>";

    char menu_choice {};
    do {
        // system("cls");
        cout << "\n1: Start new game";
        cout << "\n2: Continue current game";
        cout << "\n3: Load saved game";
        cout << "\nQ: Quit\n";
        cin >> menu_choice;

        switch (menu_choice) {
            case '1':
                // system("cls");
                cout << "Start new game";
                break;
            case '2':
                // system("cls");
                cout << "Continue current game";
                break;
            case '3':
                // system("cls");
                cout << "Load saved game";
                break;
            case 'q':
            case 'Q':
                cout << "Quit";
                break;
            default:
                cout << "You suck at typing...";
                // this_thread::sleep_until(chrono::system_clock::now() + chrono::seconds(3));
                break;
        }
    } while (menu_choice != 'Q' && menu_choice != 'q');

    return 0;
}