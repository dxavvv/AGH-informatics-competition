// Zadanie 13: Liczba e (etap I, 2023/2024)
// e = suma 1/k!; arytmetyka stałoprzecinkowa na tablicy cyfr dziesiętnych.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    const int G = 20;                 // cyfry zapasowe (błąd obcięcia)
    int d = n + 1 + G;                // indeks 0 = część całkowita
    vector<int> suma(d, 0), skl(d, 0);
    skl[0] = 1;                       // składnik 1/0! = 1
    for (int k = 0;; k++) {
        if (k > 0) {                  // skl /= k (dzielenie pisemne)
            long long r = 0;
            for (int i = 0; i < d; i++) {
                long long cur = r * 10 + skl[i];
                skl[i] = cur / k;
                r = cur % k;
            }
        }
        bool zero = true;
        for (int x : skl) if (x) { zero = false; break; }
        if (zero) break;
        int przen = 0;                // suma += skl
        for (int i = d - 1; i >= 0; i--) {
            int v = suma[i] + skl[i] + przen;
            suma[i] = v % 10;
            przen = v / 10;
        }
    }
    int wynik = 0;
    for (int i = 0; i <= n; i++) wynik += suma[i];  // część całkowita + N cyfr
    cout << wynik << "\n";
    return 0;
}
