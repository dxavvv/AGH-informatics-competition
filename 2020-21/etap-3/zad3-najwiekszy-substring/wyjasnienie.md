# Zadanie 3: Największy substring
*Etap III, 2020/21*

## Treść

Dla napisu $s$ ($|s|\le 50$) wypisać leksykograficznie największy podciąg (powstały przez usunięcie dowolnych znaków). Przykład: `test`$\to$`tt`.

## Pomysł i algorytm

Zachłannie: do wyniku trafia każdy znak, który jest $\ge$ wszystkim znakom na prawo od niego. Przechodzimy napis od końca, pamiętając największy dotąd znak.

## Krok po kroku (przejście przez kod)

Leksykograficznie największy podciąg (z usunięciem znaków) składa się z tych
znaków, które są >= wszystkich znaków na prawo od nich. Idziemy od prawej.

### `rozwiazanie`

```python
def rozwiazanie(s):
    wynik = []
    najw = ""
    for c in reversed(s):
        if c >= najw:
            wynik.append(c)
            najw = c
    return "".join(reversed(wynik))
```


**Wejście/wyjście (`main`)** — wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## Złożoność

$O(|s|)$.

## Przykład

Wejście:
```
test
```
Wyjście:
```
tt
```

## Pliki

- [`zad3.py`](zad3.py) — rozwiązanie w Pythonie (czyta stdin)
- [`zad3.cpp`](zad3.cpp) — rozwiązanie w C++17
- [`zad3.ipynb`](zad3.ipynb) — notebook z objaśnieniem krok po kroku
