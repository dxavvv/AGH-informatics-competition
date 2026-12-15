# Zadanie 2: Ciąg
*Etap III, 2024/25*

## 1. Treść

Dany jest ciąg $N\le100$ liczb pierwszych z $[2,10^{18}]$. Podzielić go na kawałki (kolejne elementy) tak, by ich sumy tworzyły rosnący ciąg geometryczny o co najmniej 3 wyrazach. Gdy podziałów jest wiele, wybrać ten o najmniejszym ilorazie. Wypisać dwa pierwsze wyrazy ciągu lub `BRAK`.

## 2. Przykład

Wejście:
```
10
3
5
2
3
7
13
5
2
2
23
```
Wyjście:
```
8 12
```

## 3. Intuicja

Po wyborze dwóch pierwszych kawałków cały ciąg geometryczny jest wyznaczony.

## 4. Algorytm

Sumy prefiksowe są ściśle rosnące, więc po wyborze granic dwóch pierwszych kawałków ($a_1,a_2$) cały podział jest wyznaczony: kolejny wyraz to $a_k a_2/a_1$ (musi być całkowity), a jego koniec musi być sumą prefiksową (słownik sum). Sprawdzamy $O(N^2)$ par początkowych, każdą w $O(N\log N)$, i wybieramy najmniejszy iloraz $a_2/a_1$. Sumy sięgają $10^{20}$ – w C++ `__int128` oraz ostrożne porównywanie ułamków bez przepełnienia.

## 5. Dlaczego to działa

Sumy prefiksowe są ściśle rosnące, więc kolejny wyraz a_k·a₂/a₁ musi kończyć się na jakiejś sumie prefiksowej – sprawdzamy w słowniku.

## 6. Przykład krok po kroku

Przykład z PDF: kawałki o sumach 8, 12, 18, 27 (iloraz 3/2).

## 7. Kod krok po kroku

Dzielimy ciąg liczb pierwszych na kawałki (kolejne elementy), których sumy
tworzą rosnący ciąg geometryczny o >= 3 wyrazach. Spośród podziałów
wybieramy ten o najmniejszym ilorazie; wypisujemy dwa pierwsze wyrazy.
Ponieważ elementy są dodatnie, po wyborze dwóch pierwszych kawałków cały
podział jest wyznaczony (kolejne granice z sum prefiksowych).

### `rozwiazanie`

```python
def rozwiazanie(c):
    n = len(c)
    pref = [0]
    for x in c:
        pref.append(pref[-1] + x)
    pozycja = {p: i for i, p in enumerate(pref)}  # suma prefiksowa -> indeks
    najlepszy = None
    for i in range(1, n - 1):
        a1 = pref[i]
        for j in range(i + 1, n):
            a2 = pref[j] - pref[i]
            if a2 <= a1:
                continue
            # sprawdzamy dalszy ciąg: a_{k+1} = a_k * a2 / a1
            koniec, a, ok, liczba = j, a2, True, 2
            while koniec < n:
                if a * a2 % a1:
                    ok = False
                    break
                a = a * a2 // a1
                nowy = pref[koniec] + a
                if nowy not in pozycja:
                    ok = False
                    break
                koniec = pozycja[nowy]
                liczba += 1
            if ok and koniec == n and liczba >= 3:
                q = Fraction(a2, a1)
                if najlepszy is None or q < najlepszy[0]:
                    najlepszy = (q, a1, a2)
    return None if najlepszy is None else (najlepszy[1], najlepszy[2])
```

1. sprawdzamy dalszy ciąg: a_{k+1} = a_k * a2 / a1

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N^3\log N)$ | $O(N)$ |
| Podejście naiwne (wszystkie podziały na kawałki (2^N)) | $O(2^N)$ | – |

**Dlaczego tak:** O(N²) par początkowych, każda sprawdzana w O(N log N). Pamięć: sumy prefiksowe i słownik O(N).

Zmienna *n*: N – liczba liczb pierwszych.

Dla n = 100 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁶ operacji, a podejście naiwne (wszystkie podziały na kawałki (2^N)) – ≈ 1,3·10³⁰.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Iloraz niecałkowity: wyraz musi być całkowity; duże sumy w __int128.

## Pliki

- [`zad2.py`](zad2.py) – Python
- [`zad2.cpp`](zad2.cpp) – C++17
- [`zad2.ipynb`](zad2.ipynb) – notebook
- [`zad2.pdf`](zad2.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
