# Zadanie 3: Największy substring
*Etap III, 2020/21*

## 1. Treść

Dla napisu $s$ ($|s|\le 50$) wypisać leksykograficznie największy podciąg (powstały przez usunięcie dowolnych znaków). Przykład: `test`$\to$`tt`.

## 2. Przykład

Wejście:
```
test
```
Wyjście:
```
tt
```

## 3. Intuicja

Największy leksykograficznie podciąg to znaki ≥ wszystkich znaków na prawo.

## 4. Algorytm

Zachłannie: do wyniku trafia każdy znak, który jest $\ge$ wszystkim znakom na prawo od niego. Przechodzimy napis od końca, pamiętając największy dotąd znak.

## 5. Dlaczego to działa

Zachłannie: bierzemy największy znak, potem największy z reszty itd.

## 6. Przykład krok po kroku

„test”: od końca t (≥), s (<t) pomijamy, e pomijamy, t (≥t) bierzemy ⇒ „tt”.

## 7. Kod krok po kroku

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

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(|s|)$ | $O(|s|)$ |
| Podejście naiwne (wszystkie podciągi i porównanie) | $O(2^{|s|})$ | – |

**Dlaczego tak:** Jedno przejście od prawej. Pamięć: wynik.

Zmienna *n*: |s| ≤ 50.

Dla n = 50 (maksymalny rozmiar danych) rozwiązanie wykonuje 50 operacji, a podejście naiwne (wszystkie podciągi i porównanie) – ≈ 1,1·10¹⁵.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Rosnący napis ⇒ tylko ostatni znak.

## Pliki

- [`zad3.py`](zad3.py) – Python
- [`zad3.cpp`](zad3.cpp) – C++17
- [`zad3.ipynb`](zad3.ipynb) – notebook
- [`zad3.pdf`](zad3.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
