# Zadanie 3: Podciąg
*Etap III, 2023/24*

## 1. Treść

Z ciągu $N\le100$ liczb naturalnych wybieramy spójny fragment długości $K$ ($1<K<N$) i wstawiamy między elementy $+$ lub $\cdot$ tak, by nie sąsiadowały dwa jednakowe operatory. Szukamy fragmentu, którego wyrażenie jest liczbą pierwszą o największym stosunku (wartość)/$K$; remis – pierwszy od lewej. Brak: `BRAK`.

**Przykład:** `7 8 6 4 7 3` $\Rightarrow$ `7+8*6+4*7` ($=83$, $83/5$).

## 2. Przykład

Wejście:
```
6
7
8
6
4
7
3
```
Wyjście:
```
7+8*6+4*7
```

## 3. Intuicja

Operatory nie mogą sąsiadować dwa jednakowe ⇒ wzorzec jest naprzemienny; są tylko 2 możliwości.

## 4. Algorytm

Operatory muszą się naprzemiennie zmieniać, więc dla fragmentu są tylko dwa wzorce (zaczynający się od $+$ lub od $\cdot$). Wartość liczymy w jednym przebiegu (suma iloczynów). Dla każdego początku i długości $K$ sprawdzamy oba wzorce testem Millera–Rabina; porównujemy ułamki wartość/$K$ dokładnie (Python: `Fraction`; C++: mnożenie krzyżowe w `__int128`). Python liczy na dowolnie dużych liczbach; C++ do 63 bitów (przy przepełnieniu wyrażenie pomijane).

## 5. Dlaczego to działa

Dla każdego fragmentu i każdego z dwóch wzorców liczymy wartość i sprawdzamy pierwszość; porównujemy ułamki wartość/K dokładnie.

## 6. Przykład krok po kroku

Fragment (7,8,6,4,7): 7+8*6+4*7=83 (pierwsza), stosunek 83/5; przykład z PDF wskazuje 7+8*6+4*7.

## 7. Kod krok po kroku

W spójnym fragmencie długości K (1 < K < N) wstawiamy między elementy
operatory + i * tak, by sąsiednie operatory różniły się (więc występują
naprzemiennie: dwa możliwe wzorce). Szukamy wyrażenia będącego liczbą
pierwszą o największym stosunku wartość / K; remis -> pierwszy od lewej.

### `pierwsza`

```python
def pierwsza(n):
    if n < 2:
        return False
    for p in BAZY:
        if n % p == 0:
            return n == p
    d, s = n - 1, 0
    while d % 2 == 0:
        d //= 2
        s += 1
    for a in BAZY:
        x = pow(a, d, n)
        if x in (1, n - 1):
            continue
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1:
                break
        else:
            return False
    return True
```

### `wartosc`

```python
def wartosc(f, plus_pierwszy):
    suma, iloczyn = 0, f[0]
    for j in range(len(f) - 1):
        mnoz = (j % 2 == 1) if plus_pierwszy else (j % 2 == 0)
        if mnoz:
            iloczyn *= f[j + 1]
        else:
            suma += iloczyn
            iloczyn = f[j + 1]
    return suma + iloczyn
```

### `napis`

```python
def napis(f, plus_pierwszy):
    czesci = [str(f[0])]
    for j in range(len(f) - 1):
        mnoz = (j % 2 == 1) if plus_pierwszy else (j % 2 == 0)
        czesci.append("*" if mnoz else "+")
        czesci.append(str(f[j + 1]))
    return "".join(czesci)
```

### `rozwiazanie`

```python
def rozwiazanie(a):
    n = len(a)
    najlepszy = None
    for start in range(n):
        for k in range(2, n):
            if start + k > n:
                break
            f = a[start:start + k]
            for plus_pierwszy in (True, False):
                w = wartosc(f, plus_pierwszy)
                if najlepszy is not None and Fraction(w, k) <= najlepszy[0]:
                    continue
                if pierwsza(w):
                    najlepszy = (Fraction(w, k), napis(f, plus_pierwszy))
    return None if najlepszy is None else najlepszy[1]
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N^2\cdot N)$ | $O(1)$ |
| Podejście naiwne (wszystkie 2^(K−1) rozmieszczeń operatorów) | $O(N\cdot 2^K)$ | – |

**Dlaczego tak:** N² fragmentów (start, K), wartość w O(K), test pierwszości Millera–Rabina. Pamięć stała.

Zmienna *n*: N – długość ciągu.

Dla n = 100 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁶ operacji, a podejście naiwne (wszystkie 2^(K−1) rozmieszczeń operatorów) – ≈ 1,3·10³⁰.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Remis ⇒ pierwszy od lewej; BRAK, jeśli brak pierwszych.

## 10. Uwagi

C++ obsługuje wartości < 2^63; wersja Python używa liczb całkowitych dowolnej wielkości.

## Pliki

- [`zad3.py`](zad3.py) – Python
- [`zad3.cpp`](zad3.cpp) – C++17
- [`zad3.ipynb`](zad3.ipynb) – notebook
- [`zad3.pdf`](zad3.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
