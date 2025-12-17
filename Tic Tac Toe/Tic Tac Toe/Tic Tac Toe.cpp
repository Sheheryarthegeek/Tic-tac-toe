#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
using namespace std;

char board[3][3];
char turn;
bool draw;
int row, col;

string player1, player2;

// ---------- RESET BOARD ----------
void reset_board() {
    char num = '1';
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = num++;

    turn = 'X';
    draw = false;
}

// ---------- DISPLAY BOARD ----------
void display_board() {
    system("cls");
    cout << "\t T I C   T A C   T O E\n\n";
    cout << " " << player1 << " [X]\n";
    cout << " " << player2 << " [O]\n\n";

    cout << "\t\t " << board[0][0] << " | " << board[0][1] << " | " << board[0][2] << "\n";
    cout << "\t\t---|---|---\n";
    cout << "\t\t " << board[1][0] << " | " << board[1][1] << " | " << board[1][2] << "\n";
    cout << "\t\t---|---|---\n";
    cout << "\t\t " << board[2][0] << " | " << board[2][1] << " | " << board[2][2] << "\n\n";
}

// ---------- PLAYER TURN ----------
void player_turn() {
    int choice;

    while (true) {
        cout << ((turn == 'X') ? player1 : player2)
            << " [" << turn << "] turn: ";
        cin >> choice;

        if (cin.fail() || choice < 1 || choice > 9) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Try again.\n";
            continue;
        }

        row = (choice - 1) / 3;
        col = (choice - 1) % 3;

        if (board[row][col] != 'X' && board[row][col] != 'O') {
            board[row][col] = turn;
            turn = (turn == 'X') ? 'O' : 'X';
            break;
        }
        else {
            cout << "Box already filled!\n";
        }
    }
}

// ---------- GAME STATUS ----------
bool isGameRunning() {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][0] == board[i][2])
            return false;
        if (board[0][i] == board[1][i] && board[0][i] == board[2][i])
            return false;
    }

    if (board[0][0] == board[1][1] && board[0][0] == board[2][2])
        return false;
    if (board[0][2] == board[1][1] && board[0][2] == board[2][0])
        return false;

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] != 'X' && board[i][j] != 'O')
                return true;

    draw = true;
    return false;
}

// ---------- USER REGISTRATION ----------
void register_user() {
    string username, password;
    system("cls");

    cout << "=== USER REGISTRATION ===\n";
    cout << "Enter username: ";
    cin >> username;
    cout << "Enter password: ";
    cin >> password;

    ofstream file("users.txt", ios::app);
    file << username << " " << password << endl;
    file.close();

    cout << "\nRegistration successful!\n";
    system("pause");
}

// ---------- USER LOGIN ----------
bool login_user(string& username) {
    string user, pass, u, p;
    system("cls");

    cout << "=== USER LOGIN ===\n";
    cout << "Username: ";
    cin >> user;
    cout << "Password: ";
    cin >> pass;

    ifstream file("users.txt");
    while (file >> u >> p) {
        if (u == user && p == pass) {
            username = user;
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// ---------- SCORE HANDLING ----------
int get_score(string name) {
    ifstream file("scores.txt");
    string pname;
    int score;

    while (file >> pname >> score)
        if (pname == name)
            return score;

    return 0;
}

void update_score(string winner) {
    int score = get_score(winner) + 10;
    ofstream file("scores.txt", ios::app);
    file << winner << " " << score << endl;
    file.close();
}

// ---------- MAIN ----------
int main() {

    int choice;
    string loggedUser1, loggedUser2;

    while (true) {
        system("cls");
        cout << "=== TIC TAC TOE LOGIN SYSTEM ===\n";
        cout << "1. Register\n";
        cout << "2. Login Player 1\n";
        cout << "3. Login Player 2\n";
        cout << "4. Start Game\n";
        cout << "5. Exit\n";
        cout << "Choose: ";
        cin >> choice;

        if (choice == 1)
            register_user();

        else if (choice == 2) {
            if (login_user(loggedUser1)) {
                cout << "Player 1 logged in successfully!\n";
                system("pause");
            }
            else {
                cout << "Login failed!\n";
                system("pause");
            }
        }

        else if (choice == 3) {
            if (login_user(loggedUser2)) {
                cout << "Player 2 logged in successfully!\n";
                system("pause");
            }
            else {
                cout << "Login failed!\n";
                system("pause");
            }
        }

        else if (choice == 4) {
            if (loggedUser1.empty() || loggedUser2.empty()) {
                cout << "Both players must login first!\n";
                system("pause");
                continue;
            }

            player1 = loggedUser1;
            player2 = loggedUser2;

            reset_board();
            display_board();

            while (isGameRunning()) {
                player_turn();
                display_board();
            }

            if (!draw) {
                if (turn == 'X') {
                    cout << player2 << " WINS!\n";
                    update_score(player2);
                }
                else {
                    cout << player1 << " WINS!\n";
                    update_score(player1);
                }
            }
            else {
                cout << "GAME DRAW!\n";
            }

            system("pause");
        }

        else if (choice == 5) {
            break;
        }
    }

    cout << "Thanks for playing!\n";
    return 0;
}
