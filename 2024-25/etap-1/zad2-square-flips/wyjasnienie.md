# Zadanie 2: Square flips
*Etap I, 2024/25*

## 1. Treść

Mamy $n$ klocków ($n\le10^5$) opisanych napisem z `b`/`w`. W jednym kroku odwracamy $K$ kolejnych klocków. Wyznaczyć minimalną liczbę kroków, po których wszystkie klocki są białe, lub $-1$.

**Przykład:** `8 3 bbbwbwwb` $\Rightarrow$ `3`.

## 2. Przykład

Wejście:
```
8 3
bbbwbwwb
```
Wyjście:
```
3
```

## 3. Intuicja

Najlewszy czarny klocek można naprawić wyłącznie odwróceniem okna zaczynającego się w nim, więc ruch jest wymuszony – zachłanny.

## 4. Algorytm

- Najlewszy czarny klocek $i$ można poprawić tylko odwróceniem okna zaczynającego się w $i$, więc jest to ruch wymuszony (zachłannie).
- Jeśli $i+K>n$, odpowiedź to $-1$.
- Aby nie odwracać okien fizycznie, utrzymujemy parzystość liczby odwróceń obejmujących bieżący klocek i tablicę różnicową zakończeń okien.

## 5. Dlaczego to działa

Każde okno odwrócone dwa razy się znosi, a pierwsze niepoprawne pole zawsze wymusza kolejne okno; jakakolwiek inna kolejność prowadzi do tego samego zbioru okien, więc liczba kroków jest minimalna.

## 6. Przykład krok po kroku

Wzór „czarny, biały, czarny, biały” (n=4, K=2): okno [0,1] ⇒ biały, czarny, czarny, biały; teraz najlewszy czarny to pozycja 1, okno [1,2] ⇒ same białe. Razem 2 kroki.

## 7. Kod krok po kroku

Zachłannie od lewej: jeśli klocek i jest czarny, musimy odwrócić okno
[i, i+K). Stan odwróceń śledzimy tablicą różnicową. Jeśli okno nie mieści
się w ciągu -> -1.

### `rozwiazanie`

```python
def rozwiazanie(n, k, s):
    koniec = [0] * (n + 1)  # koniec[i] = 1, gdy w i kończy się wpływ jednego odwrócenia
    aktywne = 0             # parzystość liczby odwróceń obejmujących bieżący klocek
    kroki = 0
    for i in range(n):
        aktywne ^= koniec[i]
        kolor_czarny = (s[i] == "b") ^ aktywne
        if kolor_czarny:
            if i + k > n:
                return -1
            kroki += 1
            aktywne ^= 1
            koniec[i + k] ^= 1
    return kroki
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(n)$ | $O(n)$ |
| Podejście naiwne (próbowanie wszystkich podzbiorów okien) | $O(2^n)$ | – |

**Dlaczego tak:** Jeden przebieg z różnicową tablicą końców okien: O(1) na klocek. Pamięć: tablica różnicowa długości n.

Zmienna *n*: n – liczba klocków.

Dla n = 10⁵ (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁵ operacji, a podejście naiwne (próbowanie wszystkich podzbiorów okien) – ≈ 10,0·10³⁰¹⁰².

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Okno wychodzące poza tablicę ⇒ −1; K=1; K=n; same białe ⇒ 0.

## Pliki

- [`zad2.py`](zad2.py) – Python
- [`zad2.cpp`](zad2.cpp) – C++17
- [`zad2.ipynb`](zad2.ipynb) – notebook
- [`zad2.pdf`](zad2.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
