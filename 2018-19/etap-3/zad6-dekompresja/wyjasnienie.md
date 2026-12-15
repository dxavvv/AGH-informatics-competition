# Zadanie 6: Dekompresja
*Etap III, 2018/19*

## 1. Treść

Napis skompresowany zawiera fragmenty `[DX]`, gdzie $D$ to cyfra, a $X$ napis (może zawierać zagnieżdżone nawiasy), oznaczające $D$ powtórzeń $X$. Rozpakować napis. Przykład: `c[6ab]c`$\to$`cababababababc`.

## 2. Przykład

Wejście:
```
c[2[3ab]]c
```
Wyjście:
```
cababababababc
```

## 3. Intuicja

Parser rekurencyjny: [DX] = D kopii X.

## 4. Algorytm

Rekurencyjny parser: sekwencja do napotkania `]`; po `[` czytamy cyfrę, rekurencyjnie sekwencję i powielamy ją.

## 5. Dlaczego to działa

Zagnieżdżenia rozwiązywane od wewnątrz; powielanie stringa jest poprawne.

## 6. Przykład krok po kroku

c[6ab]c: litera c, potem 6 powtórzeń „ab”, potem c ⇒ „cababababababc”.

## 7. Kod krok po kroku

Kompresja: [DX] = D powtórzeń X (D to cyfra, X może zawierać zagnieżdżone [..]).
Rekurencyjny parser.

### `dekompresuj`

```python
def dekompresuj(s):
    poz = 0

    def sekwencja():
        nonlocal poz
        wynik = []
        while poz < len(s) and s[poz] != "]":
            if s[poz] == "[":
                poz += 1
                d = int(s[poz])
                poz += 1
                wynik.append(sekwencja() * d)
                poz += 1  # ']'
            else:
                wynik.append(s[poz])
                poz += 1
        return "".join(wynik)

    return sekwencja()
```

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(|\text{wynik}|)$ | $O(|\text{wynik}|)$ |
| Podejście naiwne (ta sama (rozpakowywanie jest liniowe)) | $O(|\text{wynik}|)$ | – |

**Dlaczego tak:** Każdy znak wyniku generujemy raz. Pamięć: wynik + stos rekurencji.

Zmienna *n*: długość rozpakowanego napisu.

Dla n = 10⁶ (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,0·10⁶ operacji, a podejście naiwne (ta sama (rozpakowywanie jest liniowe)) – ≈ 1,0·10⁶.

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Zagnieżdżenie c[2[3ab]]c.

## Pliki

- [`zad6.py`](zad6.py) – Python
- [`zad6.cpp`](zad6.cpp) – C++17
- [`zad6.ipynb`](zad6.ipynb) – notebook
- [`zad6.pdf`](zad6.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
