# Zadanie 1: Liczba e
*Etap I, 2023/24*

## 1. Treść

Liczba $e=\sum_{k\ge0}1/k!$. Wyznaczyć $e$ z dokładnością $N$ miejsc po przecinku ($3\le N\le10000$) i wypisać sumę wszystkich cyfr.

**Przykład:** $N=4$: $2,7182$ $\Rightarrow$ `20` (cyfry są obcięte, nie zaokrąglone).

## 2. Przykład

Wejście:
```
4
```
Wyjście:
```
20
```

## 3. Intuicja

e=Σ1/k!. Wyraz t_k = t_{k−1}/k obliczamy na liczbach stałoprzecinkowych i sumujemy, aż wyraz się wyzeruje.

## 4. Algorytm

Arytmetyka stałoprzecinkowa na liczbach wielocyfrowych: składnik $t_0=1$, $t_k=t_{k-1}/k$ (dzielenie przez małą liczbę), suma składników do wyzerowania się. Liczymy z kilkoma cyframi zapasowymi (błąd obcięcia), po czym obcinamy do $N$ cyfr. W Pythonie wystarczą duże liczby całkowite (z wyłączonym limitem długości konwersji do napisu), w C++ tablica cyfr dziesiętnych.

## 5. Dlaczego to działa

Błąd obcięcia każdego dzielenia to ≤1 jednostka ostatniego miejsca, więc po K krokach ≤K; kilka cyfr zapasowych pokrywa ten błąd przed obcięciem do N cyfr.

## 6. Przykład krok po kroku

Dla N=3: 2,718 → cyfry po przecinku 7,1,8 → suma 16.

## 7. Kod krok po kroku

Liczymy e = sum 1/k! arytmetyką stałoprzecinkową na dużych liczbach
całkowitych, ucinamy do N miejsc po przecinku i sumujemy cyfry.

### `rozwiazanie`

```python
def rozwiazanie(n):
    zapas = 30  # dodatkowe cyfry chroniące przed błędem zaokrągleń
    jeden = 10 ** (n + zapas)
    suma, skladnik, k = 0, jeden, 0
    while skladnik:
        suma += skladnik
        k += 1
        skladnik //= k
    obciety = suma // 10 ** zapas  # e * 10^N (obcięte, bez zaokrąglania)
    return sum(map(int, str(obciety)))
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(K\cdot N)$ | $O(N)$ |
| Podejście naiwne (obliczenia na liczbach zmiennoprzecinkowych o ustalonej precyzji (błąd, brak dokładności N cyfr)) | $\text{nieosiągalne}$ | – |

**Dlaczego tak:** Liczba składników K≈3300 (do wyzerowania N! ≈ 10^N), każdy krok to dzielenie liczby N-cyfrowej przez małą liczbę: O(N). Pamięć: jedna liczba N-cyfrowa.

Zmienna *n*: N – liczba cyfr po przecinku.

Dla n = 10⁴ (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁸ operacji, a podejście naiwne (obliczenia na liczbach zmiennoprzecinkowych o ustalonej precyzji (błąd, brak dokładności N cyfr)) – ≈ 1,0·10⁸.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Cyfry zapasowe przeciw błędowi; wyłączenie limitu konwersji dużych int→str w Pythonie.

## Pliki

- [`zad1.py`](zad1.py) – Python
- [`zad1.cpp`](zad1.cpp) – C++17
- [`zad1.ipynb`](zad1.ipynb) – notebook
- [`zad1.pdf`](zad1.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
