# Zadanie 2: Połowienie
*Etap I, 2020/21*

## 1. Treść

Tablica $A$ dodatnich liczb ($N,K\le10^6$, $A_i\le10^9$). Można wykonać co najwyżej $K$ operacji $A_i\gets\lfloor A_i/2\rfloor$. Wyznaczyć minimalną sumę.

**Przykład:** `20 7 5 4`, $K=3\Rightarrow$ `17`.

## 2. Przykład

Wejście:
```
4 3
20 7 5 4
```
Wyjście:
```
17
```

## 3. Intuicja

Zysk z podzielenia x to ⌈x/2⌉, rośnie z x, więc zawsze opłaca się dzielić największy element.

## 4. Algorytm

Zysk z podzielenia $x$ wynosi $x-\lfloor x/2\rfloor=\lceil x/2\rceil$ i rośnie z $x$, więc zawsze dzielimy największy element (kopiec maksimum). Po podzieleniu wkładamy $\lfloor x/2\rfloor$ z powrotem. Gdy największy to 0, kończymy.

## 5. Dlaczego to działa

Argument wymiany: zamiana dzielenia mniejszego elementu na większy nie zmniejsza zysku.

## 6. Przykład krok po kroku

Tablica (10,3), K=2: dzielimy 10→5, potem 5→2 ⇒ suma 5.

## 7. Kod krok po kroku

Co najwyżej K operacji A[i] -> floor(A[i]/2), minimalna suma.
Zachłannie: zawsze dzielimy największy element (kopiec).

### `rozwiazanie`

```python
def rozwiazanie(a, k):
    kopiec = [-x for x in a]  # kopiec maksimum przez ujemne wartości
    heapq.heapify(kopiec)
    for _ in range(k):
        x = -kopiec[0]
        if x == 0:
            break
        heapq.heapreplace(kopiec, -(x // 2))
    return -sum(kopiec)
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O((N+K)\log N)$ | $O(N)$ |
| Podejście naiwne (K razy przeszukanie liniowe maksimum) | $O(N\cdot K)$ | – |

**Dlaczego tak:** K operacji na kopcu (każda O(log N)) plus budowa kopca O(N). Pamięć: kopiec N.

Zmienna *n*: N – rozmiar tablicy.

Dla n = 10⁶ (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 2,0·10⁷ operacji, a podejście naiwne (K razy przeszukanie liniowe maksimum) – ≈ 1,0·10¹².

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Elementy 0 (koniec dzielenia); K większe niż potrzebne.

## Pliki

- [`zad2.py`](zad2.py) – Python
- [`zad2.cpp`](zad2.cpp) – C++17
- [`zad2.ipynb`](zad2.ipynb) – notebook
- [`zad2.pdf`](zad2.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
