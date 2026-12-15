# Zadanie 2: Liczby Armstronga
*Etap III, 2025/26*

## 1. Treść

Liczba Armstronga jest równa sumie swoich cyfr podniesionych do potęgi równej liczbie cyfr. Liczba *zbliżona* do liczby Armstronga to taka, której ta suma $S$ różni się od niej co najwyżej cyfrą jedności, tj.\ $\lfloor S/10\rfloor=\lfloor n/10\rfloor$ (np.\ 13: $S=10$; 46 nie, bo $S=52$). Policzyć takie liczby mniejsze od $N\le10^{10}$.

**Przykład:** $N=50\Rightarrow$ `15`.

## 2. Przykład

Wejście:
```
50
```
Wyjście:
```
15
```

## 3. Intuicja

Suma potęg cyfr zależy tylko od multizbioru cyfr, nie od kolejności.

## 4. Algorytm

Suma $S$ zależy tylko od multizbioru cyfr. Dla każdej długości $k\le10$ przeglądamy wszystkie multizbiory $k$ cyfr (co najwyżej $\binom{19}{9}=92378$), liczymy $S=\sum d^k$ i sprawdzamy 10 liczb z dziesiątki zawierającej $S$: czy mają $k$ cyfr, są $<N$ i spełniają definicję. Wyniki zbieramy w zbiorze (bez powtórzeń). Poprawność potwierdzono porównaniem z brute-force dla małych $N$.

## 5. Dlaczego to działa

Liczba jest zbliżona, gdy ⌊S/10⌋=⌊n/10⌋, więc kandydaci to 10 liczb z dziesiątki zawierającej S; sprawdzamy je wprost.

## 6. Przykład krok po kroku

N=50: 1,…,9,13,14,24,25,35,45 ⇒ 15 liczb.

## 7. Kod krok po kroku

Liczba n jest zbliżona do liczby Armstronga, gdy suma S cyfr podniesionych do
potęgi k (k = liczba cyfr) różni się od n co najwyżej cyfrą jedności, czyli
S // 10 == n // 10 (np. 13: S=10, 46 nie: S=52). Zliczamy takie n < N.
Zamiast przeglądać wszystkie n (do 10^10), dla każdego multizbioru k cyfr
liczymy S = suma d^k; szukane n leży w tej samej dziesiątce co S.

### `f`

```python
def f(n, k):
    return sum(int(c) ** k for c in str(n))
```

### `rozwiazanie`

```python
def rozwiazanie(gran):
    znalezione = set()
    for k in range(1, len(str(gran - 1)) + 1 if gran > 1 else 1):
        for cyfry in combinations_with_replacement(range(10), k):
            s = sum(d ** k for d in cyfry)
            for n in range(s // 10 * 10, s // 10 * 10 + 10):
                if 1 <= n < gran and len(str(n)) == k and f(n, k) // 10 == n // 10:
                    znalezione.add(n)
    return len(znalezione)
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(\binom{k+9}{9}\cdot 10)$ | $O(\text{wyniki})$ |
| Podejście naiwne (sprawdzenie każdej liczby <10^10) | $O(10^{10})$ | – |

**Dlaczego tak:** Dla długości k≤10 przeglądamy multizbiory cyfr (≤C(19,9)=92 378), każdy z 10 kandydatami. Pamięć: zbiór wyników.

Zmienna *n*: liczba multizbiorów cyfr (≤92 378).

Dla n = 9.2·10⁴ (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 9,2·10⁴ operacji, a podejście naiwne (sprawdzenie każdej liczby <10^10) – ≈ 9,2·10⁴.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Liczby jednocyfrowe są liczbami Armstronga; zbiór eliminuje duplikaty.

## 10. Uwagi

Przyjęta definicja: S/10 == n/10 (dzielenie całkowite). Pierwsza próba (|S−n| ≤ ostatnia cyfra) błędnie wliczała 46.

## Pliki

- [`zad2.py`](zad2.py) – Python
- [`zad2.cpp`](zad2.cpp) – C++17
- [`zad2.ipynb`](zad2.ipynb) – notebook
- [`zad2.pdf`](zad2.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
