# Zadanie 3: Wspólna cyfra
*Etap III, 2017/18*

## 1. Treść

Dany jest ciąg $N<10^6$ liczb $a_i<10^9$. Znaleźć długość najdłuższego spójnego fragmentu, którego wszystkie liczby mają wspólną cyfrę. Przykład: `12 24 9844 1490 2381 3 72`$\to 3$.

## 2. Przykład

Wejście:
```
7
12
24
9844
1490
2381
3
72
```
Wyjście:
```
3
```

## 3. Intuicja

Dla każdej cyfry d liczymy najdłuższą serię kolejnych liczb zawierających d.

## 4. Algorytm

Dla każdej cyfry $d$ utrzymujemy długość bieżącej serii kolejnych liczb zawierających $d$ i aktualizujemy maksimum.

## 5. Dlaczego to działa

Wspólna cyfra istnieje wtedy i tylko wtedy, gdy któraś cyfra d występuje w każdej liczbie fragmentu.

## 6. Przykład krok po kroku

12 24 9844 1490 2381 3 72 ⇒ cyfra 4 w (24,9844,1490) ⇒ 3.

## 7. Kod krok po kroku

Najdłuższy spójny fragment liczb mających wspólną cyfrę. Dla każdej cyfry d
liczymy najdłuższą serię kolejnych liczb zawierających d; wynik = maksimum.
Wejście: opcjonalnie N, potem liczby (rozdzielone białymi znakami).

### `rozwiazanie`

```python
def rozwiazanie(liczby):
    najlepszy = 0
    biezace = [0] * 10
    for x in liczby:
        cyfry = set(x)
        for d in range(10):
            if str(d) in cyfry:
                biezace[d] += 1
                if biezace[d] > najlepszy:
                    najlepszy = biezace[d]
            else:
                biezace[d] = 0
    return najlepszy
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(10\cdot N)$ | $O(1)$ |
| Podejście naiwne (sprawdzanie wszystkich fragmentów) | $O(N^2)$ | – |

**Dlaczego tak:** Dla każdej liczby 10 liczników. Pamięć: 10 liczników.

Zmienna *n*: N<10^6.

Dla n = 10⁶ (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁶ operacji, a podejście naiwne (sprawdzanie wszystkich fragmentów) – ≈ 1,0·10¹².

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Liczby jako napisy.

## 10. Uwagi

Wejście: opcjonalnie liczba N, a potem liczby (Python wykrywa N automatycznie; C++ oczekuje N).

## Pliki

- [`zad3.py`](zad3.py) – Python
- [`zad3.cpp`](zad3.cpp) – C++17
- [`zad3.ipynb`](zad3.ipynb) – notebook
- [`zad3.pdf`](zad3.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
