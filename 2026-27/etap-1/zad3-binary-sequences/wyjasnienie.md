# Zadanie 3: Binary sequences
*Etap I, 2026/27*

## 1. Treść

Dla $N$ liczb ($3\le N\le50$, wartości $1$–$255$) tworzymy ich zapisy binarne.
Zapisy umieszczamy w tablicy z dowolnymi przesunięciami, pod warunkiem że na
żadnej pozycji nie ma więcej niż jednej jedynki. Należy wyznaczyć minimalną
długość tablicy; jeśli przekracza 64, wypisać `BRAK`.

**Przykład:** dla `17 9 4` wynikiem jest `6`.

## 2. Przykład

Wejście:
```
3
17 9 4
```
Wyjście:
```
6
```

## 3. Intuicja

Każdy zapis binarny to maska jedynek. Ułożenie ma sens, gdy po przesunięciu maski nie nakładają się na siebie. Szukamy najkrótszej tablicy, dla której da się wszystkie umieścić.

## 4. Algorytm

- Każdy zapis to maska bitowa jedynek oraz długość $d$ (zera końcowe też
  zajmują miejsce w tablicy).
- Ograniczenie dolne na długość: $\max\bigl(\sum \text{liczba jedynek},\ \max d\bigr)$.
  Gdy suma jedynek $>64$, od razu `BRAK`.
- Dla kolejnych długości $L=$ dolne ograniczenie, \dots, $64$ sprawdzamy
  przeszukiwaniem z nawrotami, czy da się ułożyć wszystkie ciągi:
  dla każdego ciągu próbujemy kolejnych przesunięć $p$ takich, że
  $p+d\le L$ i maska przesunięta o $p$ nie koliduje z zajętymi
  pozycjami (operacja `AND` na 64-bitowej liczbie).
- Optymalizacje: ciągi sortujemy malejąco wg liczby jedynek;
  identyczne liczby układamy w rosnących przesunięciach (eliminacja
  symetrii); zapamiętujemy stany bez rozwiązania $(i,\text{zajęte},\text{start})$.
- Pierwsza długość, dla której się udało, jest odpowiedzią. Brak
  sukcesu do $64$ $\Rightarrow$ `BRAK`.

## 5. Dlaczego to działa

Długość tablicy ≥ sumy jedynek oraz ≥ najdłuższego zapisu, więc zaczynamy od tego dolnego ograniczenia i zwiększamy; pierwsza długość, dla której nawroty znajdą układ, jest minimalna.

## 6. Przykład krok po kroku

Zapisy 101 i 11: razem 4 jedynki, najdłuższy ma 3 bity, więc L≥4. Dla L=4 każde ułożenie koliduje (101 zajmuje bity {0,2} lub {1,3}, a 11 nie mieści się w wolnych). Dla L=5: 101 na {0,2}, 11 na {3,4} – działa, wynik 5.

## 7. Kod krok po kroku

Układamy zapisy binarne liczb (z przesunięciami) tak, by żadna pozycja nie
zawierała więcej niż jednej jedynki. Szukamy minimalnej długości tablicy;
jeśli przekracza 64 -> BRAK.

### `rozwiazanie`

```python
def rozwiazanie(liczby):
    ciagi = []  # (liczba, długość, maska jedynek; bit i <-> i-ty znak zapisu)
    for x in liczby:
        s = bin(x)[2:]
        maska = sum(1 << i for i, c in enumerate(s) if c == "1")
        ciagi.append((x, len(s), maska))
    jedynki = sum(bin(m).count("1") for _, _, m in ciagi)
    if jedynki > MAKS:
        return None  # każda jedynka zajmuje osobną komórkę
    # Najpierw ciągi z największą liczbą jedynek (najbardziej ograniczające).
    ciagi.sort(key=lambda c: (-bin(c[2]).count("1"), -c[1], c[0]))
    dolne = max(jedynki, max(d for _, d, _ in ciagi))

    for dlugosc in range(dolne, MAKS + 1):
        porazki = set()

        def szukaj(i, zajete, start):
            """Czy da się ułożyć ciągi i, i+1, ... w tablicy długości dlugosc."""
            if i == len(ciagi):
                return True
            klucz = (i, zajete, start)
            if klucz in porazki:
                return False
            x, d, m = ciagi[i]
            # Identyczne liczby układamy w rosnących przesunięciach (bez symetrii).
            od = start if i > 0 and ciagi[i - 1][0] == x else 0
            for p in range(od, dlugosc - d + 1):
                if not (zajete & (m << p)):
                    nowy_start = p + 1
                    if szukaj(i + 1, zajete | (m << p), nowy_start):
                        return True
            porazki.add(klucz)
            return False

        if szukaj(0, 0, 0):
            return dlugosc
    return None
```

1. Najpierw ciągi z największą liczbą jedynek (najbardziej ograniczające).
2. Identyczne liczby układamy w rosnących przesunięciach (bez symetrii).

### `main`
Wczytuje dane ze standardowego wejścia, wywołuje rozwiązanie i wypisuje wynik.

## 8. Złożoność

| | Czas | Pamięć |
|---|---|---|
| **To rozwiązanie** | $O(N\cdot 64\cdot c^N)\ \text{(przycinanie)}$ | $O(N+64)$ |
| Podejście naiwne (wszystkie przesunięcia każdego ciągu niezależnie: 64^N układów) | $O(64^N)$ | – |

**Dlaczego tak:** Przeszukiwanie z nawrotami: każdy ciąg ma ≤64 przesunięć, ale kolizje obcinają drzewo; najgorszy przypadek jest wykładniczy. Pamięć: głębokość rekurencji N oraz maska 64-bitowa zajętości.

Zmienna *n*: N – liczba liczb (ciągów bitów).

Dla n = 50 (maksymalny rozmiar danych) rozwiązanie wykonuje ≈ 1,1·10¹⁵ operacji, a podejście naiwne (wszystkie przesunięcia każdego ciągu niezależnie: 64^N układów) – ≈ 2,0·10⁹⁰ (liczone dla n = 300 w wykładniku).

![Wykres złożoności](zlozonosc.svg)

## 9. Przypadki brzegowe

Suma jedynek >64 ⇒ BRAK od razu; zera końcowe też zajmują miejsce w tablicy; identyczne ciągi można układać w stałej kolejności (przycinanie symetrii).

## Pliki

- [`zad3.py`](zad3.py) – Python
- [`zad3.cpp`](zad3.cpp) – C++17
- [`zad3.ipynb`](zad3.ipynb) – notebook
- [`zad3.pdf`](zad3.pdf) – opis w PDF
- [`zlozonosc.svg`](zlozonosc.svg) – wykres
