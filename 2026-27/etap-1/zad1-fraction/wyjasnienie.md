# Zadanie 1: Fraction
*Etap I, 2026/27*

## Treść

Dany jest ułamek $\frac{L}{M}$ ($1\le L<M\le 100$). Należy znaleźć najmniejszy
ułamek $\frac{A}{B}>\frac{L}{M}$, którego rozwinięcie dziesiętne ma dokładnie
$P$ miejsc przed okresem i dokładnie $Q$ miejsc w okresie ($0\le P,Q\le 10$).
Wynik ma być w postaci nieskracalnej.

**Przykład:** dla `1 4` i `1 1` wynikiem jest `23 90`
($0,2(5)$).

## Pomysł i algorytm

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

## Krok po kroku (przejście przez kod)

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

**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

Pętla wykonuje się niewielką stałą liczbę razy (spora część $N$ jest poprawna);
każdy krok to $O(\log D + d(Q)\cdot\log)$ operacji na dużych liczbach.
Mianownik sięga ok.\ $10^{20}$, więc w C++ używamy `__int128`.

## Przykład

Wejście:
```
1 4
1 1
```
Wyjście:
```
23 90
```

## Pliki

- [`zad1.py`](zad1.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad1.cpp`](zad1.cpp) — rozwiązanie w C++17
- [`zad1.ipynb`](zad1.ipynb) — notebook z objaśnieniem krok po kroku
