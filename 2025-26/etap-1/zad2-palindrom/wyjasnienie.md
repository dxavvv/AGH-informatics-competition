# Zadanie 2: Palindrom
*Etap I, 2025/26*

## 1. Treść

W tablicy $N\times N$ ($5\le N\le100$) liter $A..Z$ ukryto palindrom o długości $K\ge5$ (nie będący fragmentem innego) oraz jego kopię. Występuje on w tablicy dokładnie dwa razy, w dowolnych kierunkach (poziomo, pionowo, ukośnie). Należy go wypisać.

## 2. Przykład

Wejście:
```
6
ABCDEF
CAFCXM
FHCKEZ
JLBFGL
BACFCA
ZKDHCA
```
Wyjście:
```
ACFCA
```

## 3. Intuicja

Palindrom czytany wstecz jest taki sam, więc wystarczą 4 kierunki (poziomo, pionowo, 2 przekątne). Dla każdego środka rozszerzamy palindrom, dopóki końce się zgadzają.

## 4. Algorytm

- Ponieważ palindrom czytany wstecz jest taki sam, wystarczą 4 kierunki: poziomo, pionowo i dwie przekątne.
- Dla każdego kierunku i każdego środka (nieparzystego i parzystego) rozszerzamy palindrom symetrycznie, dopóki znaki końców się zgadzają. Każdy palindrom o długości $\ge5$ zapisujemy w słowniku (liczymy wystąpienia).
- Kandydaci to napisy z dokładnie dwoma wystąpieniami; wybieramy najdłuższy (krótsze fragmenty ukrytego palindromu też występują dwa razy, ale są od niego krótsze).

## 5. Dlaczego to działa

Szukany palindrom występuje dokładnie dwa razy i jest najdłuższy z takich; jego krótsze fragmenty też występują dwa razy, ale są krótsze, więc wybór najdłuższego kandydata z dwoma wystąpieniami jest poprawny.

## 6. Przykład krok po kroku

W przykładzie palindrom ACFCA leży na głównej przekątnej, a jego kopia w przedostatnim wierszu; oba trafiają do słownika z licznikiem 2.

## 7. Kod krok po kroku

Szukamy najdłuższego palindromu (długość >= 5), który występuje w tablicy
dokładnie dwa razy (poziomo, pionowo lub ukośnie).

### `rozwiazanie`

```python
def rozwiazanie(t):
    n = len(t)
    licznik = Counter()
    for dr, dc in KIERUNKI:
        for r in range(n):
            for c in range(n):
                # Dwa typy środków: nieparzysty (len=1) i parzysty (len=2).
                for dl in (1, 2):
                    if dl == 2:
                        r2, c2 = r + dr, c + dc
                        if not (0 <= r2 < n and 0 <= c2 < n) or t[r][c] != t[r2][c2]:
                            continue
                    # Rozszerzamy segment [koniec1 .. koniec2] symetrycznie.
                    r1, c1 = r, c
                    r2, c2 = r + dr * (dl - 1), c + dc * (dl - 1)
                    dlugosc = dl
                    s = t[r1][c1] if dl == 1 else t[r1][c1] + t[r2][c2]
                    while True:
                        if dlugosc >= 5:
                            licznik[s] += 1
                        r1 -= dr; c1 -= dc; r2 += dr; c2 += dc
                        if not (0 <= r1 < n and 0 <= c1 < n and 0 <= r2 < n and 0 <= c2 < n):
                            break
                        if t[r1][c1] != t[r2][c2]:
                            break
                        s = t[r1][c1] + s + t[r2][c2]
                        dlugosc += 2
    kandydaci = [s for s, k in licznik.items() if k == 2]
    return max(kandydaci, key=len) if kandydaci else ""
```

1. Dwa typy środków: nieparzysty (len=1) i parzysty (len=2).
2. Rozszerzamy segment [koniec1 .. koniec2] symetrycznie.

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(4N^2\cdot L)$ | $O(N^2)$ |
| Podejście naiwne (dla każdej pary pól i każdego kierunku porównywanie napisów) | $O(N^4)$ | – |

**Dlaczego tak:** 4 kierunki × N² środków × rozszerzanie o długość L palindromu (mała w losowej tablicy). Pamięć: słownik z palindromami ≥5 znaków.

Zmienna *n*: N – bok tablicy.

Dla n = 100 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁴ operacji, a podejście naiwne (dla każdej pary pól i każdego kierunku porównywanie napisów) – ≈ 1,0·10⁴.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Palindromy parzystej i nieparzystej długości; palindrom ≥5 znaków; fragmenty krótsze wchodzą do słownika, ale przegrywają długością.

## Pliki

- [`zad2.py`](zad2.py) – Python
- [`zad2.cpp`](zad2.cpp) – C++17
- [`zad2.ipynb`](zad2.ipynb) – notebook
- [`zad2.pdf`](zad2.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
