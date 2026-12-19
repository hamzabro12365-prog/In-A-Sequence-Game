#include <iostream>
using namespace std;
#include <conio.h>
#include <windows.h>
#include<time.h>

void color(int k)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, k);
}


#define MAXROW 100
#define MAXCOL 200

void init(int& turn, int& R, int& C, int& winc, char board[][MAXCOL], char pname[][MAXCOL], char psymbol[]) {
    cout << "ENTER ROWS OF BOARD: ";
    cin >> R;
    cout << "ENTER COLUMS OF BOARD: ";
    cin >> C;
    cout << "ENTER HOW MANY IN A ROW TO WIN: ";
    cin >> winc;
    turn = rand() % 2;
    cin.ignore();
    cout << "Enter player's name: ";
    cin.getline(pname[0],100);
    cout << "Enter "<<pname[0]<< "'s symbol: ";
    cin >> psymbol[0];
    cout << "Enter Computers symbol: ";
    cin >> psymbol[1];
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            board[r][c] = '-';
        }
    }
}

void init2(int& nop, int& turn, int& R, int& C, int& winc, char board[][MAXCOL], char pname[][MAXCOL], char psymbol[]) {
    color(11);
    cout << "ENTER NUMBER OF PLAYERS: ";
    do {
        cin >> nop;
        if (nop <= 1) {
            cout << "INVALID" << endl;
            cout << "ENTER AGAIN: ";
        }
    } while (nop <= 1);
    cout << "ENTER ROWS OF BOARD: ";
    cin >> R;
    cout << "ENTER COLUMS OF BOARD: ";
    cin >> C;
    cout << "ENTER HOW MANY IN A ROW TO WIN: ";
    cin >> winc;
    turn = rand() % nop;
    cin.ignore();
    for (int i = 0; i < nop; i++)
    {
        cout << "ENTER PLAYER " << i + 1 << "'s NAME: ";
        cin.getline(pname[i], 100);
    }
    for (int i = 0; i < nop; i++) {
        cout << "ENTER " << pname[i] << "'s SYMBOL: ";
        cin >> psymbol[i];
    }
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            board[r][c] = '-';
        }
    }
}



void displayBoard(char board[][MAXCOL], int R, int C, char psymbol[]) {
    system("cls");
    for (int ri = 0; ri < R; ri++) {
        for (int ci = 0; ci < C; ci++) {
            if (board[ri][ci] == psymbol[0]) {
                color(2);
                cout << board[ri][ci] << "   ";
            }
            else
                if (board[ri][ci] == psymbol[1]) {
                color(1);
                cout << board[ri][ci] << "   ";
            }
            else{
                color(12);
                cout << board[ri][ci] << "   ";
            }
        }
        cout << endl;
    }
}

bool isPresent(char board[][MAXCOL],int r,int c, char psymbol[], int nop,int & i) {
    for (i = 0; i < nop; i++) {
        if (board[r][c] == psymbol[i])
            return true;
    }
    return false;
}

void displayBoard2(char board[][MAXCOL], int R, int C, char psymbol[],int pcolor[],int nop) {
    system("cls");
    int i;
    for (int ri = 0; ri < R; ri++) {
        for (int ci = 0; ci < C; ci++) {
            if (isPresent(board, ri, ci, psymbol, nop,i)) {
                color(pcolor[i]);
                cout << board[ri][ci] << " ";
            }
            else
            {
                color(12);
                cout << board[ri][ci] << " ";
            }
        }
        cout << endl;
    }
}

void displayMsg(char pname[], char psymbol) {
    cout << "ITS " << pname << "'s TURN WITH SYMBOL " << psymbol << endl;
}

void SelectPos(int& r, int& c) {
    cout << "ENTER ROW AND COLUMN: ";
    cin >> r;
    cin >> c;
    r--;
    c--;
}

bool isValid(char board[][MAXCOL], int r, int c, int R, int C) {
    if (r < 0 or r > R or c < 0 or c > C or board[r][c] != '-')
        return false;
    return true;
}

void updateBoard(char board[][MAXCOL], int r, int c, char psymbol) {
    board[r][c] = psymbol;
}

void TurnChange(int& turn) {
    turn = (turn + 1) % 2;
}
void TurnChange2(int& turn, int nop) {
    turn = (turn + 1) % nop;
}
bool horizon(char board[][MAXCOL], char psymbol, int r, int c, int winc, int R, int C) {
    if (c + (winc - 1) >= C)
        return false;
    for (int x = 0; x < winc; x++) {
        if (board[r][c + x] != psymbol)
            return false;
    }
    return true;
}

bool verticle(char board[][MAXCOL], char psymbol, int r, int c, int winc, int R, int C) {
    if (r - (winc - 1) < 0)
        return false;
    for (int x = 0; x < winc; x++) {
        if (board[r - x][c] != psymbol)
            return false;
    }
    return true;
}

bool diagup(char board[][MAXCOL], char psymbol, int r, int c, int winc, int R, int C) {
    if (r - (winc - 1) < 0 or c + (winc - 1) >= C)
        return false;
    for (int x = 0; x < winc; x++) {
        if (board[r - x][c + x] != psymbol)
            return false;
    }
    return true;
}

bool diagdown(char board[][MAXCOL], char psymbol, int r, int c, int winc, int R, int C) {
    if (r + (winc - 1) < 0 or c + (winc - 1) >= C)
        return false;
    for (int x = 0; x < winc; x++) {
        if (board[r + x][c + x] != psymbol)
            return false;
    }
    return true;
}

bool isWin(char board[][MAXCOL], char psymbol, int r, int c, int R, int C, int winc) {
    for (int ri = 0; ri < R; ri++) {
        for (int ci = 0; ci < C; ci++) {
            if (diagdown(board, psymbol, ri, ci, winc, R, C) or diagup(board, psymbol, ri, ci, winc, R, C) or verticle(board, psymbol, ri, ci, winc, R, C) or horizon(board, psymbol, ri, ci, winc, R, C)) {
                return true;
            }
        }
    }
    return false;
}

bool isDraw(char board[][MAXCOL], int R, int C) {
    for (int ri = 0; ri < R; ri++) {
        for (int ci = 0; ci < C; ci++) {
            if (board[ri][ci] == '-')
                return false;
        }
    }
    return true;
}

void Compmove(char board[][MAXCOL], int& r, int& c, int R,int C, char psymbol [], int winc){
    char temp[MAXROW][MAXCOL];
    cout << "COMPUTER IS THINKING...." << endl;
    Sleep(800);
    for (int ri = 0; ri < R; ri++){
        for (int ci = 0; ci < C; ci++){
            temp[ri][ci] = board[ri][ci];
        }
    }
    for (int w = winc; w > 1; w--) {
        for (int ri = 0; ri < R; ri++){
            for (int ci = 0; ci < C; ci++) {
                if (isValid(temp, ri, ci, R, C)) {
                    temp[ri][ci] = psymbol[0];
                    if (isWin(temp, psymbol[0], ri, ci, R, C, winc)) {
                        temp[ri][ci] = '-';
                        r = ri;
                        c = ci;
                        return;
                    }
                    else
                        temp[ri][ci] = '-';
                }
            }
        }
        for (int ri = 0; ri < R; ri++) {
            for (int ci = 0; ci < C; ci++) {
                if (isValid(temp, ri, ci, R, C)) {
                    temp[ri][ci] = psymbol[1];
                    if (isWin(temp, psymbol[1], ri, ci, R, C, winc)) {
                        r = ri;
                        c = ci;
                        temp[ri][ci] = '-';
                        return;
                    }
                    else
                        temp[ri][ci] = '-';
                }
            }
        }
    }
    do {
        r = rand() % R;
        c = rand() % C;
    } while (!isValid(board,r,c,R,C));
}


int main() {
    srand(time(0));
    int nop, turn, winc, row, col, R, C, r, c, pcolor[MAXROW] = {9,10,11,12,13,14,15,2,3,4,5,6};
    char pname[MAXROW][MAXCOL], board[MAXROW][MAXCOL], psymbol[MAXROW];
    char x;
    color(10);
    cout << "ENTER 'c' TO PLAY AGAINST COMPUTER" << endl;
    color(12);
    cout << "ENTER 'm' TO PLAY MULTIPLAYER" << endl;
    do {
        color(14);
        cout << "CHOICE: ";
        cin >> x;
        if (x != 'm' and x != 'c')
            color(4);
            cout << "INVALID!!!"<<endl;
    } while (x != 'm' and x != 'c');
    system("cls");
    color(11);
    if (x == 'c') {
        init(turn, R, C, winc, board, pname, psymbol);
        displayBoard(board, R, C, psymbol);
        do {
            cout << endl;
            if (turn == 0) {
                color(2);
                displayMsg(pname[turn], psymbol[turn]);
                do {
                    color(2);
                    SelectPos(r, c);
                    if (isValid(board, r, c, R, C) == false) {
                        color(12);
                        cout << "INVALID!!!!" << endl;
                    }
                } while (isValid(board, r, c, R, C) == false);
            }
            else {
                color(1);
                Compmove(board, r, c, R, C, psymbol, winc);
            }
            updateBoard(board, r, c, psymbol[turn]);
            displayBoard(board, R, C, psymbol);
            if (isWin(board, psymbol[turn], r, c, R, C, winc)) {
                color(14);
                if (turn == 0)
                    cout << "CONGRATS " << pname[turn] << " YOURE THE WINNER";
                else
                    cout << "OHOOO COMPUTER WON:(";
                break;
            }
            else
            {
                if (isDraw(board, R, C)) {
                    color(11);
                    cout << "OHOO ITS A DRAW ";
                    cout << pname[0] << " and Computer both WIN:)";
                    break;
                }
            }
            TurnChange(turn);
        } while (true);
    }
    else
    {
        color(12);
        init2(nop, turn, R, C, winc, board, pname, psymbol);
        displayBoard2(board, R, C, psymbol, pcolor, nop);
        do {
            cout << endl;
            color(pcolor[turn]);
            displayMsg(pname[turn], psymbol[turn]);
            do {
                SelectPos(r, c);
                if (isValid(board, r, c, R, C) == false)
                    cout << "INVALID!!!!";
            } while (isValid(board, r, c, R, C) == false);
            color(12);
            updateBoard(board, r, c, psymbol[turn]);
            displayBoard2(board, R, C,psymbol,pcolor,nop);
            if (isWin(board, psymbol[turn], r, c, R, C, winc)) {
                color(14);
                cout << "CONGRATS " << pname[turn] << " YOURE THE WINNER";
                break;
            }
            else
            {
                if (isDraw(board, R, C)) {
                    color(11);
                    cout << "OHOO ITS A DRAW ";
                    for (int i = 0; i < nop; i++) {
                        cout << pname[i] << " ";
                    }
                    cout << "YOU ALL WIN:)";
                    break;
                }
            }
            TurnChange2(turn, nop);
        } while (true);
    }
    _getch();
    return 0;
}
