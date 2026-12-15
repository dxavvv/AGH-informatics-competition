# Zadanie 2: Lamps
*Etap I, 2026/27*

## 1. Treść

Aleja ma $N$ latarni ($3\le N\le100$), każda z 256 diod LED o mocy 1 W.
Dane jest, ile diod w każdej latarni jest uszkodzonych ($\le 50$).
Można wyłączyć latarnie, ale nie więcej niż dwie kolejne. Należy obliczyć
maksymalne ograniczenie poboru mocy.

**Przykład:** dla `10` i `28 20 30 20 29 28 21 30 20 18`
wynikiem jest `1637`.

## 2. Przykład

Wejście:
```
10
28 20 30 20 29 28 21 30 20 18
```
Wyjście:
```
1637
```

## 3. Intuicja

O przyszłości decyduje wyłącznie to, ile latarni z rzędu jest wyłączonych na końcu (0, 1 lub 2). Reszta historii nie ma znaczenia, więc wystarczy trzystanowe DP.

## 4. Algorytm

Programowanie dynamiczne. Moc $i$-tej latarni to $m_i=256-u_i$ ($u_i$ –
liczba uszkodzonych diod). Stan: $dp[j]$ – maksymalna oszczędność, gdy
ostatnie $j\in\{0,1,2\}$ latarni jest wyłączonych. Przejścia dla kolejnej latarni:
\begin{align*}
dp'[0] &= \max(dp[0],dp[1],dp[2]) &&\text{(latarnia włączona)}

dp'[1] &= dp[0]+m_i &&\text{(wyłączona po włączonej)}

dp'[2] &= dp[1]+m_i &&\text{(druga wyłączona z rzędu)}
\end{align*}
Początek: $dp=(0,-\infty,-\infty)$. Wynik: $\max_j dp[j]$.

## 5. Dlaczego to działa

Każda poprawna konfiguracja jest ciągiem stanów 0→0/1→2→0, a przejścia dp odpowiadają dokładnie dozwolonym wyborom (zakaz trzeciej wyłączonej z rzędu). Maksimum po ostatnim kroku obejmuje wszystkie konfiguracje.

## 6. Przykład krok po kroku

Moce 10, 20, 30, 40: trzeba zostawić włączoną co najmniej jedną z latarni {1,2,3} i jedną z {2,3,4}. Najtaniej włączyć latarnię 2 (20), więc oszczędność to 100−20=80.

## 7. Kod krok po kroku

Wyłączamy część latarni (nie więcej niż dwie kolejne), maksymalizując
oszczędność mocy. Moc latarni = 256 - liczba uszkodzonych diod.

### `rozwiazanie`

```python
def rozwiazanie(uszkodzone):
    # dp[j] = maks. oszczędność, gdy na końcu jest j kolejnych wyłączonych lamp.
    dp = [0, MINUS_NIESKONCZONOSC, MINUS_NIESKONCZONOSC]
    for u in uszkodzone:
        moc = 256 - u
        dp = [
            max(dp),            # lampa włączona -> seria wyłączonych się zeruje
            dp[0] + moc,        # wyłączona, poprzednia włączona
            dp[1] + moc,        # wyłączona, poprzednia też wyłączona
        ]
    return max(dp)
```

1. dp[j] = maks. oszczędność, gdy na końcu jest j kolejnych wyłączonych lamp.

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N)$ | $O(1)$ |
| Podejście naiwne (sprawdzenie wszystkich podzbiorów wyłączonych latarni) | $O(2^N\cdot N)$ | – |

**Dlaczego tak:** Jeden przebieg po latarniach, w każdym kroku stała liczba operacji na trzech wartościach dp. Pamięć: tylko dp[0..2] (bez tablicy N×3).

Zmienna *n*: N – liczba latarni.

Dla n = 100 (maksymalny rozmiar danych) rozwiązanie wykonuje 100 operacji, a podejście naiwne (sprawdzenie wszystkich podzbiorów wyłączonych latarni) – ≈ 1,3·10³².

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Latarnie na krawędziach (brak sąsiada), brak możliwości wyłączenia wszystkich, minus nieskończoność jako stan niedostępny na początku.

## Pliki

- [`zad2.py`](zad2.py) – Python
- [`zad2.cpp`](zad2.cpp) – C++17
- [`zad2.ipynb`](zad2.ipynb) – notebook
- [`zad2.pdf`](zad2.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
