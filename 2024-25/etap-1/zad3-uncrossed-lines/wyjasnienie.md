# Zadanie 3: Uncrossed lines
*Etap I, 2024/25*

## 1. Treść

Dane są tablice $T_1,T_2$ ($n_1,n_2\le500$). Łączymy odcinkami równe liczby $T_1[i]=T_2[j]$ tak, by odcinki się nie przecinały i nie dzieliły końców. Wyznaczyć największą liczbę odcinków.

**Przykład:** `1 3 7 1 7 5` i `1 9 2 5 1` $\Rightarrow$ `2`.

## 2. Przykład

Wejście:
```
6 5
1 3 7 1 7 5
1 9 2 5 1
```
Wyjście:
```
2
```

## 3. Intuicja

Nieprzecinające się odcinki łączące równe wartości zachowują kolejność w obu tablicach – to dokładnie najdłuższy wspólny podciąg (LCS).

## 4. Algorytm

Nieprzecinające się odcinki zachowują kolejność w obu tablicach, więc zadanie to najdłuższy wspólny podciąg (LCS):
$dp[i][j]=dp[i-1][j-1]+1$ gdy $T_1[i]=T_2[j]$, w przeciwnym razie $\max(dp[i-1][j],dp[i][j-1])$.

## 5. Dlaczego to działa

Klasyczna rekurencja LCS: gdy T₁[i]=T₂[j], dołączamy parę; inaczej bierzemy lepszy z dwóch prefiksów.

## 6. Przykład krok po kroku

T₁=(1,4,2), T₂=(1,2,4): LCS to (1,4) lub (1,2), długość 2.

## 7. Kod krok po kroku

Maksymalna liczba nieprzecinających się odcinków = długość najdłuższego
wspólnego podciągu (LCS), programowanie dynamiczne.

### `rozwiazanie`

```python
def rozwiazanie(a, b):
    dp = [0] * (len(b) + 1)  # dp[j] = LCS prefiksu a (dotąd) i b[:j]
    for x in a:
        poprz = 0  # dp[i-1][j-1]
        for j in range(1, len(b) + 1):
            tmp = dp[j]
            dp[j] = poprz + 1 if x == b[j - 1] else max(dp[j], dp[j - 1])
            poprz = tmp
    return dp[len(b)]
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(n_1\cdot n_2)$ | $O(n_1\cdot n_2)$ |
| Podejście naiwne (sprawdzanie wszystkich par podciągów) | $O(2^{n_1+n_2})$ | – |

**Dlaczego tak:** Wypełniamy tabelę dp o rozmiarze (n₁+1)×(n₂+1), każda komórka w O(1). Pamięć może spaść do O(n₂) przy trzymaniu tylko dwóch wierszy.

Zmienna *n*: n₁=n₂ – długości tablic.

Dla n = 500 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 2,5·10⁵ operacji, a podejście naiwne (sprawdzanie wszystkich par podciągów) – ≈ 1,1·10³⁰¹ (liczone dla n = 1000 w wykładniku).

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Brak wspólnych wartości ⇒ 0; powtórzenia wartości.

## Pliki

- [`zad3.py`](zad3.py) – Python
- [`zad3.cpp`](zad3.cpp) – C++17
- [`zad3.ipynb`](zad3.ipynb) – notebook
- [`zad3.pdf`](zad3.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
