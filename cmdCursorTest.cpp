//
// Created by BigWigi on 07/12/2026.
//
#include <cmath>
#include <iostream>

using namespace std;

static int cursorTest() {
    double inputCurrency {0.0};
    cout << "Total £:";
    cin >> inputCurrency;
    int remainder {0};
    remainder = inputCurrency * 100;

    int fiftyPound = remainder / 5000;
    remainder %= 5000;

    int twentyPound = remainder / 2000;
    remainder %= 2000;

    int tenPound = remainder / 1000;
    remainder %= 1000;

    int fivePound = remainder / 500;
    remainder %= 500;

    int twoPound = remainder / 200;
    remainder %= 200;

    int onePound = remainder / 100;
    remainder %=  100;

    int fiftyP = remainder / 50;
    remainder %= 50;

    int twentyP = remainder / 20;
    remainder %= 20;

    int tenP = remainder / 10;
    remainder %= 10;

    int fiveP = remainder / 5;
    remainder %= 5;

    int twoP = remainder / 2;
    remainder %= 2;

    int oneP = remainder;


    cout <<"\n £50: " << fiftyPound;
    cout <<"\n £20: " << twentyPound;
    cout <<"\n £10: " << tenPound;
    cout <<"\n £5: " << fivePound;
    cout <<"\n £2: " << twoPound;
    cout <<"\n £1: " << onePound;
    cout <<"\n £0.50: " << fiftyP;
    cout <<"\n £0.20: " << twentyP;
    cout <<"\n £0.10: " << tenP;
    cout <<"\n £0.05: " << fiveP;
    cout <<"\n £0.02: " << twoP;
    cout <<"\n £0.01: " << oneP;
    return 0;
}