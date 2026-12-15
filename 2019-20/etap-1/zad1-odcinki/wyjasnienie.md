# Zadanie 1: Odcinki
*Etap I, 2019/20*

## 1. Treść

Z odcinków o długości $AL$ budujemy $N$ odcinków o długości $DL$ (operacje: przecięcie, sklejenie), używając najmniej oryginałów, a przy tym najmniej cięć. Wypisać minimalną liczbę cięć.

**Przykłady:** `4 5 4` $\Rightarrow$ `3`; `5 500 1000` $\Rightarrow$ `3`.

## 2. Przykład

Wejście:
```
5 500 1000
```
Wyjście:
```
3
```

## 3. Intuicja

Układając oryginały w jedną linię, granice odcinków docelowych wypadają w punktach j·DL; cięcie jest potrzebne tam, gdzie nie ma granicy oryginału.

## 4. Algorytm

Minimalna liczba oryginałów to $\lceil N\cdot DL/AL\rceil$. Układamy oryginały jeden za drugim (sklejanie jest bezkosztowe); granice docelowych odcinków wypadają w punktach $j\cdot DL$, $j=1..N$. Cięcie jest konieczne dokładnie w tych punktach, które nie są granicą oryginału, tj.\ gdy $(j\cdot DL)\bmod AL\ne0$ (dla $j=N$ jest to odcięcie reszty ostatniego oryginału).

## 5. Dlaczego to działa

Cięcie w punkcie wymaga dokładnie jednego cięcia, a sklejanie nic nie kosztuje – więc liczba cięć to liczba j z (j·DL) mod AL ≠ 0.

## 6. Przykład krok po kroku

AL=10, DL=3, N=4: punkty 3,6,9,12 – trzy z nich nie są granicami oryginału, a 12 wymaga odcięcia reszty.

## 7. Kod krok po kroku

Potrzebujemy N odcinków DL z jak najmniejszej liczby odcinków AL, a przy
tym z minimalną liczbą cięć. Układamy oryginały jeden za drugim (sklejanie
jest darmowe); granice docelowych odcinków wypadają w punktach j*DL.
Cięcie jest potrzebne w każdym punkcie j*DL (j=1..N), który nie jest
granicą oryginału, czyli gdy (j*DL) mod AL != 0.

### `rozwiazanie`

```python
def rozwiazanie(n, dl, al):
    return sum(1 for j in range(1, n + 1) if (j * dl) % al != 0)
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N)$ | $O(1)$ |
| Podejście naiwne (symulacja cięć i sklejeń) | $O(N\cdot AL)$ | – |

**Dlaczego tak:** Jedna pętla po j=1..N z jednym działaniem modulo. Pamięć stała.

Zmienna *n*: N – liczba odcinków.

Dla n = 10⁶ (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁶ operacji, a podejście naiwne (symulacja cięć i sklejeń) – ≈ 1,0·10¹².

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Wynik zależy od ⌈N·DL/AL⌉ oryginałów; dokładne dzielenie całkowite.

## Pliki

- [`zad1.py`](zad1.py) – Python
- [`zad1.cpp`](zad1.cpp) – C++17
- [`zad1.ipynb`](zad1.ipynb) – notebook
- [`zad1.pdf`](zad1.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
