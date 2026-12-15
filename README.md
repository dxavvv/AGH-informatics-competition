# AGH Informatics Competition

Rozwiązania zadań z informatyki (**etap I** i **etap III**) olimpiady Diament AGH.
Źródło: https://www.diament.agh.edu.pl/kategoria-zadan/informatyka/ (etap II to matematyka – pominięty).

## Struktura

```
ROK/                      np. 2022-23
└── etap-1/  lub etap-3/
    ├── tresci.md         treści wszystkich zadań etapu (tekst)
    ├── tresci.pdf        oryginalny PDF z treściami
    └── zadN-nazwa/
        ├── zadN.cpp          rozwiązanie C++17 (komentarze po polsku)
        ├── zadN.py           rozwiązanie Python 3 (komentarze po polsku, czyta stdin)
        ├── wyjasnienie.md    treść, intuicja, algorytm, dowód poprawności, przykład krok po kroku,
        │                     kod, złożoność (czas i pamięć w notacji O) z wykresem, przypadki brzegowe
        ├── zadN.ipynb        notebook: to samo, kod podzielony na kroki + uruchomienie na przykładzie
        ├── zadN.pdf          to samo w PDF (do czytania offline)
        └── zlozonosc.svg     wykres klas złożoności (czas i pamięć)
```

## Uruchamianie

```bash
cd 2022-23/etap-1/zad4-labirynt
g++ -std=c++17 -O2 zad4.cpp -o zad4 && ./zad4 < wejscie.txt
python3 zad4.py < wejscie.txt
jupyter notebook zad4.ipynb
```

## Lista zadań

### 2017/18 — etap 3  ([treści](2017-18/etap-3/tresci.md))
- [1. liczby armstronga odwrocenie](2017-18/etap-3/zad1-liczby-armstronga-odwrocenie/wyjasnienie.md)
- [2. fibonacci sumy fragmentow](2017-18/etap-3/zad2-fibonacci-sumy-fragmentow/wyjasnienie.md)
- [3. wspolna cyfra](2017-18/etap-3/zad3-wspolna-cyfra/wyjasnienie.md)
- [4. skoki po czynnikach pierwszych](2017-18/etap-3/zad4-skoki-po-czynnikach-pierwszych/wyjasnienie.md)
- [5. podzial na liczby pierwsze](2017-18/etap-3/zad5-podzial-na-liczby-pierwsze/wyjasnienie.md)
- [6. najmniejsza nieosiagalna suma](2017-18/etap-3/zad6-najmniejsza-nieosiagalna-suma/wyjasnienie.md)

### 2018/19 — etap 3  ([treści](2018-19/etap-3/tresci.md))
- [1. ostatnia niezerowa cyfra silni](2018-19/etap-3/zad1-ostatnia-niezerowa-cyfra-silni/wyjasnienie.md)
- [2. super palindromy pierwsze](2018-19/etap-3/zad2-super-palindromy-pierwsze/wyjasnienie.md)
- [3. cyfry pierwiastka](2018-19/etap-3/zad3-cyfry-pierwiastka/wyjasnienie.md)
- [4. kwadrat z najwieksza liczba punktow](2018-19/etap-3/zad4-kwadrat-z-najwieksza-liczba-punktow/wyjasnienie.md)
- [5. kolejne jedynki](2018-19/etap-3/zad5-kolejne-jedynki/wyjasnienie.md)
- [6. dekompresja](2018-19/etap-3/zad6-dekompresja/wyjasnienie.md)

### 2019/20 — etap 1  ([treści](2019-20/etap-1/tresci.md))
- [1. odcinki](2019-20/etap-1/zad1-odcinki/wyjasnienie.md)
- [2. ukryte liczby pierwsze](2019-20/etap-1/zad2-ukryte-liczby-pierwsze/wyjasnienie.md)
- [3. xor](2019-20/etap-1/zad3-xor/wyjasnienie.md)
- [4. krol i pionki](2019-20/etap-1/zad4-krol-i-pionki/wyjasnienie.md)
- [5. podzial studentow](2019-20/etap-1/zad5-podzial-studentow/wyjasnienie.md)
- [6. wieze](2019-20/etap-1/zad6-wieze/wyjasnienie.md)

### 2020/21 — etap 1  ([treści](2020-21/etap-1/tresci.md))
- [1. macierz](2020-21/etap-1/zad1-macierz/wyjasnienie.md)
- [2. polowienie](2020-21/etap-1/zad2-polowienie/wyjasnienie.md)
- [3. pary](2020-21/etap-1/zad3-pary/wyjasnienie.md)
- [4. jednokwadratowe liczby pierwsze](2020-21/etap-1/zad4-jednokwadratowe-liczby-pierwsze/wyjasnienie.md)
- [5. rownanie a b c d e](2020-21/etap-1/zad5-rownanie-a-b-c-d-e/wyjasnienie.md)
- [6. labirynt z usunieciem sciany](2020-21/etap-1/zad6-labirynt-z-usunieciem-sciany/wyjasnienie.md)

### 2020/21 — etap 3  ([treści](2020-21/etap-3/tresci.md))
- [1. last digit](2020-21/etap-3/zad1-last-digit/wyjasnienie.md)
- [2. odd divisor](2020-21/etap-3/zad2-odd-divisor/wyjasnienie.md)
- [3. najwiekszy substring](2020-21/etap-3/zad3-najwiekszy-substring/wyjasnienie.md)
- [4. ring](2020-21/etap-3/zad4-ring/wyjasnienie.md)
- [5. the or game](2020-21/etap-3/zad5-the-or-game/wyjasnienie.md)

### 2022/23 — etap 1  ([treści](2022-23/etap-1/tresci.md))
- [1. fibonacci zadanie testowe](2022-23/etap-1/zad1-fibonacci-zadanie-testowe/wyjasnienie.md)
- [2. liczba wymierna](2022-23/etap-1/zad2-liczba-wymierna/wyjasnienie.md)
- [3. liczby zlozone](2022-23/etap-1/zad3-liczby-zlozone/wyjasnienie.md)
- [4. labirynt](2022-23/etap-1/zad4-labirynt/wyjasnienie.md)
- [5. liczba pierwsza](2022-23/etap-1/zad5-liczba-pierwsza/wyjasnienie.md)
- [6. ciag](2022-23/etap-1/zad6-ciag/wyjasnienie.md)

### 2022/23 — etap 3  ([treści](2022-23/etap-3/tresci.md))
- [1. sudoku](2022-23/etap-3/zad1-sudoku/wyjasnienie.md)
- [2. przekatne](2022-23/etap-3/zad2-przekatne/wyjasnienie.md)
- [3. przedzialy](2022-23/etap-3/zad3-przedzialy/wyjasnienie.md)
- [4. rurociag](2022-23/etap-3/zad4-rurociag/wyjasnienie.md)
- [5. przelot](2022-23/etap-3/zad5-przelot/wyjasnienie.md)

### 2023/24 — etap 1  ([treści](2023-24/etap-1/tresci.md))
- [1. liczba e](2023-24/etap-1/zad1-liczba-e/wyjasnienie.md)
- [2. zgodny sasiad](2023-24/etap-1/zad2-zgodny-sasiad/wyjasnienie.md)
- [3. slowo](2023-24/etap-1/zad3-slowo/wyjasnienie.md)
- [4. dzialki](2023-24/etap-1/zad4-dzialki/wyjasnienie.md)
- [5. wyspy](2023-24/etap-1/zad5-wyspy/wyjasnienie.md)

### 2023/24 — etap 3  ([treści](2023-24/etap-3/tresci.md))
- [1. ciag arytmetyczny](2023-24/etap-3/zad1-ciag-arytmetyczny/wyjasnienie.md)
- [2. ogrod z lustrami](2023-24/etap-3/zad2-ogrod-z-lustrami/wyjasnienie.md)
- [3. podciag](2023-24/etap-3/zad3-podciag/wyjasnienie.md)
- [4. prostokaty](2023-24/etap-3/zad4-prostokaty/wyjasnienie.md)
- [5. wyrazenie](2023-24/etap-3/zad5-wyrazenie/wyjasnienie.md)

### 2024/25 — etap 1  ([treści](2024-25/etap-1/tresci.md))
- [1. number of islands](2024-25/etap-1/zad1-number-of-islands/wyjasnienie.md)
- [2. square flips](2024-25/etap-1/zad2-square-flips/wyjasnienie.md)
- [3. uncrossed lines](2024-25/etap-1/zad3-uncrossed-lines/wyjasnienie.md)
- [4. maximal dot product](2024-25/etap-1/zad4-maximal-dot-product/wyjasnienie.md)

### 2024/25 — etap 3  ([treści](2024-25/etap-3/tresci.md))
- [1. bieg](2024-25/etap-3/zad1-bieg/wyjasnienie.md)
- [2. ciag](2024-25/etap-3/zad2-ciag/wyjasnienie.md)
- [3. skok](2024-25/etap-3/zad3-skok/wyjasnienie.md)
- [4. woda](2024-25/etap-3/zad4-woda/wyjasnienie.md)

### 2025/26 — etap 1  ([treści](2025-26/etap-1/tresci.md))
- [1. algebraf](2025-26/etap-1/zad1-algebraf/wyjasnienie.md)
- [2. palindrom](2025-26/etap-1/zad2-palindrom/wyjasnienie.md)
- [3. podzial](2025-26/etap-1/zad3-podzial/wyjasnienie.md)
- [4. skoczek](2025-26/etap-1/zad4-skoczek/wyjasnienie.md)

### 2025/26 — etap 3  ([treści](2025-26/etap-3/tresci.md))
- [1. kwadrat magiczny](2025-26/etap-3/zad1-kwadrat-magiczny/wyjasnienie.md)
- [2. liczby armstronga](2025-26/etap-3/zad2-liczby-armstronga/wyjasnienie.md)
- [3. przesuwanka](2025-26/etap-3/zad3-przesuwanka/wyjasnienie.md)
- [4. tautologia](2025-26/etap-3/zad4-tautologia/wyjasnienie.md)

### 2026/27 — etap 1  ([treści](2026-27/etap-1/tresci.md))
- [1. fraction](2026-27/etap-1/zad1-fraction/wyjasnienie.md)
- [2. lamps](2026-27/etap-1/zad2-lamps/wyjasnienie.md)
- [3. binary sequences](2026-27/etap-1/zad3-binary-sequences/wyjasnienie.md)
- [4. trip](2026-27/etap-1/zad4-trip/wyjasnienie.md)

## Status i uwagi
- **Python**: każde rozwiązanie uruchamiane na przykładzie (wynik widoczny w notebooku i w `wyjasnienie.md`); większość przykładów pochodzi z oryginalnych treści.
- **PDF** powstały z HTML (KaTeX) drukowanego przez Edge, nie przez LaTeX. **Wykresy złożoności** pokazują klasę rozwiązania na tle klas odniesienia (teoretyczne, nie pomiary czasu).
- **C++**: pliki **nie były kompilowane ani testowane** (brak `g++` w środowisku autora) – mogą wymagać drobnych poprawek.
- Pominięte: etap III 2019/20 (odwołany – COVID); etap I 2017/18 i 2018/19 (według plików to matematyka).
- Niektóre treści są niejednoznaczne – przyjęte interpretacje opisano w sekcji „Uwagi” w `wyjasnienie.md` danego zadania (np. 2023/24 etap I zad. 3, 2022/23 etap I zad. 1, 2025/26 etap III zad. 2).
