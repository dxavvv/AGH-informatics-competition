// Zadanie 23: Ciąg (etap I, 2022/2023)
// Najdłuższy spójny fragment (>=3) będący ciągiem geometrycznym.
// Ilorazy a[i+1]/a[i] porównujemy mnożeniem na krzyż.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> L(n), M(n);
    for (int i = 0; i < n; i++) cin >> L[i] >> M[i];
    // iloraz i = (L[i+1]*M[i]) / (M[i+1]*L[i])
    int najlepszy = 0, seria = 1;
    for (int i = 1; i + 1 < n; i++) {
        long long n1 = L[i + 1] * M[i], d1 = M[i + 1] * L[i];
        long long n0 = L[i] * M[i - 1], d0 = M[i] * L[i - 1];
        seria = (n1 * d0 == n0 * d1) ? seria + 1 : 1;
        najlepszy = max(najlepszy, seria);
    }
    if (najlepszy >= 2) cout << najlepszy + 1 << "\n";
    else cout << "BRAK\n";
    return 0;
}
