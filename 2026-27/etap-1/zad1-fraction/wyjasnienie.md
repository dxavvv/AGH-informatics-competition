# Zadanie 1: Fraction
*Etap I, 2026/27*

## 1. Treść

Dany jest ułamek $\frac{L}{M}$ ($1\le L<M\le 100$). Należy znaleźć najmniejszy
ułamek $\frac{A}{B}>\frac{L}{M}$, którego rozwinięcie dziesiętne ma dokładnie
$P$ miejsc przed okresem i dokładnie $Q$ miejsc w okresie ($0\le P,Q\le 10$).
Wynik ma być w postaci nieskracalnej.

**Przykład:** dla `1 4` i `1 1` wynikiem jest `23 90`
($0,2(5)$).

## 2. Przykład

Wejście:
```
1 4
1 1
```
Wyjście:
```
23 90
```

## 3. Intuicja

Ułamek o preokresie P i okresie Q zawsze da się zapisać jako N/D, gdzie D=10^P(10^Q−1). Zamiast przeglądać wszystkie ułamki, przeglądamy tylko liczniki N przy ustalonym D.

## 4. Algorytm

- Każdy ułamek o preokresie $P$ i okresie $Q$ ma postać
  $\frac{N}{D}$, gdzie $D=10^P(10^Q-1)$ (dla $Q=0$: $D=10^P$).
- Najmniejsze $N$ spełniające $\frac{N}{D}>\frac{L}{M}$ to
  $N=\lfloor LD/M\rfloor+1$.
- Zwiększamy $N$, dopóki rozwinięcie nie ma *dokładnie* $(P,Q)$:
  - preokres równy $P$ (dla $P>0$) $\Leftrightarrow$ $10\nmid N$,
  - okres: niech $R=10^Q-1$, $B=R/\gcd(N,R)$. Wymagamy $B\ne1$
    (inaczej ułamek jest skończony) oraz $B\nmid 10^d-1$ dla
    każdego właściwego dzielnika $d\mid Q$, $d<Q$ (okres nie jest krótszy).
- Wynik: $N/\gcd(N,D)$ oraz $D/\gcd(N,D)$.
Ponieważ przeglądamy kolejne $N$ rosnąco, pierwszy poprawny to najmniejszy ułamek.

## 5. Dlaczego to działa

Ułamki N/D rosną razem z N, więc zaczynając od najmniejszego N, dla którego N/D > L/M, i zwiększając N o 1, napotykamy kandydatów w porządku rosnącym. Pierwszy, którego rozwinięcie ma dokładnie (P,Q), jest najmniejszym szukanym.

## 6. Przykład krok po kroku

Dla L/M=1/4 i P=Q=1: D=10·9=90, N=⌊90/4⌋+1=23. Ułamek 23/90=0,2(5) ma preokres 1 i okres 1, więc wynik to „23 90”.

## 7. Kod krok po kroku

Szukamy najmniejszego ułamka A/B > L/M, którego rozwinięcie dziesiętne ma
dokładnie P cyfr przed okresem i okres o długości dokładnie Q.

### `rozwiazanie`

```python
def rozwiazanie(L, M, P, Q):
    # Każdy ułamek o preokresie P i okresie Q ma postać N / D,
    # gdzie D = 10^P * (10^Q - 1) (dla Q = 0: D = 10^P).
    R = 10 ** Q - 1 if Q > 0 else 1
    D = 10 ** P * R
    # Najmniejsze N, dla którego N/D > L/M (ściśle).
    N = L * D // M + 1
    while True:
        # Preokres dokładnie P <=> N niepodzielne przez 10 (gdy P > 0).
        if P > 0 and N % 10 == 0:
            N += 1
            continue
        if Q > 0:
            # Po skróceniu mianownik części okresowej to B = R / gcd(N, R).
            B = R // gcd(N, R)
            # B = 1 oznaczałoby ułamek skończony (okres 0).
            # Okres dokładnie Q <=> B nie dzieli 10^d - 1 dla właściwych d | Q.
            if B == 1 or any(Q % d == 0 and (10 ** d - 1) % B == 0
                             for d in range(1, Q)):
                N += 1
                continue
        g = gcd(N, D)
        return N // g, D // g
```

1. Każdy ułamek o preokresie P i okresie Q ma postać N / D,
2. gdzie D = 10^P * (10^Q - 1) (dla Q = 0: D = 10^P).
3. Najmniejsze N, dla którego N/D > L/M (ściśle).
4. Preokres dokładnie P <=> N niepodzielne przez 10 (gdy P > 0).
5. Po skróceniu mianownik części okresowej to B = R / gcd(N, R).
6. B = 1 oznaczałoby ułamek skończony (okres 0).
7. Okres dokładnie Q <=> B nie dzieli 10^d - 1 dla właściwych d | Q.

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(K\cdot\log D)$ | $O(1)$ |
| Podejście naiwne (przeglądanie wszystkich ułamków A/B po kolei i liczenie ich okresu) | $O(D)$ | – |

**Dlaczego tak:** Pętla wykonuje się K razy (K – mała stała: większość N jest poprawna). Każdy krok to NWD i kilka dzieleń na liczbach rzędu D, czyli O(log D). Pamięć: kilka zmiennych całkowitych.

Zmienna *n*: D – mianownik ułamka o danym (P,Q), D=10^P(10^Q−1).

Dla n = 10²⁰ (maksymalny rozmiar danych) rozwiązanie wykonuje 66 operacji, a podejście naiwne (przeglądanie wszystkich ułamków A/B po kolei i liczenie ich okresu) – ≈ 1,0·10²⁰.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Q=0 (rozwinięcie skończone: D=10^P); P=0 (czysto okresowe); wynik trzeba skrócić NWD; okres ma być *dokładnie* Q, a nie jego dzielnik.

## Pliki

- [`zad1.py`](zad1.py) – Python
- [`zad1.cpp`](zad1.cpp) – C++17
- [`zad1.ipynb`](zad1.ipynb) – notebook
- [`zad1.pdf`](zad1.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
