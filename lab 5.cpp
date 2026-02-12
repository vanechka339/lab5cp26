#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

// Розмір консольного поля
const int WIDTH = 60;
const int HEIGHT = 30;

void clearScreen(vector<vector<char>>& screen) {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            screen[i][j] = ' ';
}

void printScreen(const vector<vector<char>>& screen) {
    // Малюємо рамку зверху
    for (int j = 0; j < WIDTH + 2; j++) cout << "-";
    cout << endl;

    for (int i = 0; i < HEIGHT; i++) {
        cout << "|"; // Ліва межа
        for (int j = 0; j < WIDTH; j++) {
            cout << screen[i][j];
        }
        cout << "|" << endl; // Права межа
    }

    for (int j = 0; j < WIDTH + 2; j++) cout << "-";
    cout << endl;
}

// --- ЗАВДАННЯ 1.2: ЛІНІЯ БЕЗ'Є ---
void drawBezier(vector<vector<char>>& screen) {
    double x[4], y[4];
    cout << "Введіть координати 4 точок (X від 0 до 59, Y від 0 до 29):\n";
    for (int i = 0; i < 4; i++) {
        cout << "P" << i + 1 << " (x y): ";
        cin >> x[i] >> y[i];
    }

    // Обчислюємо 100 точок на кривій для плавності
    for (double t = 0; t <= 1.0; t += 0.01) {
        double invT = 1.0 - t;
        int curX = pow(invT, 3) * x[0] + 3 * pow(invT, 2) * t * x[1] + 3 * invT * pow(t, 2) * x[2] + pow(t, 3) * x[3];
        int curY = pow(invT, 3) * y[0] + 3 * pow(invT, 2) * t * y[1] + 3 * invT * pow(t, 2) * y[2] + pow(t, 3) * y[3];

        if (curX >= 0 && curX < WIDTH && curY >= 0 && curY < HEIGHT) {
            screen[curY][curX] = '*'; // Малюємо точку кривої
        }
    }

    // Позначаємо контрольні точки цифрами
    for (int i = 0; i < 4; i++) {
        if (x[i] >= 0 && x[i] < WIDTH && y[i] >= 0 && y[i] < HEIGHT)
            screen[(int)y[i]][(int)x[i]] = '1' + i;
    }
}

// --- ЗАВДАННЯ 2.8: КИЛИМ СЕРПІНСЬКОГО ---
void sierpinski(vector<vector<char>>& screen, int x, int y, int w, int h, int order) {
    if (order == 0) {
        for (int i = 0; i < h; i++) {
            for (int j = 0; j < w; j++) {
                if (x + j < WIDTH && y + i < HEIGHT) screen[y + i][x + j] = '#';
            }
        }
    }
    else {
        int newW = w / 3;
        int newH = h / 3;
        if (newW < 1 || newH < 1) return;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                // Правило: кути та центр
                if ((i % 2 == 0 && j % 2 == 0) || (i == 1 && j == 1)) {
                    sierpinski(screen, x + j * newW, y + i * newH, newW, newH, order - 1);
                }
            }
        }
    }
}

int main() {
    setlocale(LC_ALL, "Ukrainian");
    vector<vector<char>> screen(HEIGHT, vector<char>(WIDTH, ' '));
    int choice;

    do {
        clearScreen(screen);
        cout << "\nМеню:\n1. Крива Без'є\n2. Килим Серпінського\n0. Вихід\nВибір: ";
        cin >> choice;

        if (choice == 1) {
            drawBezier(screen);
            printScreen(screen);
        }
        else if (choice == 2) {
            int k;
            cout << "Введіть порядок фракталу K (рекомендую 2): ";
            cin >> k;
            sierpinski(screen, 0, 0, WIDTH, HEIGHT, k);
            printScreen(screen);
        }
    } while (choice != 0);

    return 0;
}