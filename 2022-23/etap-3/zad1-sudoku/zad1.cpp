// Zadanie 49: Sudoku (etap III, 2022/2023)
// Zamieniono dwa małe kwadraty 3x3; sprawdzamy wszystkie 36 par.
#include <bits/stdc++.h>
using namespace std;

int t[9][9];

bool poprawne() {
    for (int i = 0; i < 9; i++) {
        int w = 0, k = 0, b = 0;
        for (int j = 0; j < 9; j++) {
            w |= 1 << t[i][j];
            k |= 1 << t[j][i];
            b |= 1 << t[i / 3 * 3 + j / 3][i % 3 * 3 + j % 3];
        }
        if (w != 1022 || k != 1022 || b != 1022) return false;
    }
    return true;
}

void zamien(int a, int b) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            swap(t[a / 3 * 3 + i][a % 3 * 3 + j], t[b / 3 * 3 + i][b % 3 * 3 + j]);
}

int main() {
    for (auto& w : t) for (int& x : w) cin >> x;
    for (int a = 0; a < 9; a++)
        for (int b = a + 1; b < 9; b++) {
            zamien(a, b);
            if (poprawne()) { cout << a + 1 << " " << b + 1 << "\n"; return 0; }
            zamien(a, b);
        }
    cout << "BRAK\n";
    return 0;
}
