# AGH Informatics Competition

Rozwiązania zadań z informatyki (etap I i etap III) Olimpiady Diament AGH.
Źródło zadań: https://www.diament.agh.edu.pl/kategoria-zadan/informatyka/
(etap II to matematyka – pominięty).

## Struktura

| Katalog | Zawartość |
|---|---|
| `cpp/zadXX.cpp` | rozwiązanie C++17 |
| `python/zadXX.py` | rozwiązanie Python 3 (czyta ze standardowego wejścia) |
| `docs/zadXX.tex` | opis: treść, algorytm, złożoność, implementacja |
| `docs/zadXX.pdf` | skompilowany opis (`pdflatex docs/zadXX.tex`) |
| `notebooks/zadXX.ipynb` | opcjonalnie, ten sam kod w Jupyterze |

## Uruchamianie

```bash
g++ -std=c++17 -O2 cpp/zad01.cpp -o zad01 && ./zad01 < wejscie.txt
python3 python/zad01.py < wejscie.txt
```

## Lista zadań

Numeracja `zadXX` jest globalna (kolejność dodawania). Dla każdego zadania są: `cpp/`, `python/`, `docs/*.tex`.

### Etap I 2026/27
| Nr | Tytuł |
|---|---|
| zad01 | Fraction |
| zad02 | Lamps |
| zad03 | Binary sequences |
| zad04 | Trip |

### Etap I 2025/26
| Nr | Tytuł |
|---|---|
| zad05 | Algebraf |
| zad06 | Palindrom |
| zad07 | Podział |
| zad08 | Skoczek |

### Etap I 2024/25
| Nr | Tytuł |
|---|---|
| zad09 | Number of islands |
| zad10 | Square flips |
| zad11 | Uncrossed lines |
| zad12 | Maximal dot product |

### Etap I 2023/24
| Nr | Tytuł |
|---|---|
| zad13 | Liczba e |
| zad14 | Zgodny sąsiad |
| zad15 | Słowo |
| zad16 | Działki |
| zad17 | Wyspy |

### Etap I 2022/23
| Nr | Tytuł |
|---|---|
| zad18 | Fibonacci (zadanie testowe) |
| zad19 | Liczba wymierna |
| zad20 | Liczby złożone |
| zad21 | Labirynt |
| zad22 | Liczba pierwsza |
| zad23 | Ciąg |

### Etap I 2020/21
| Nr | Tytuł |
|---|---|
| zad24 | Macierz |
| zad25 | Połowienie |
| zad26 | Pary |
| zad27 | Jednokwadratowe liczby pierwsze |
| zad28 | Równanie A+B+C+D=E |
| zad29 | Labirynt z usunięciem ściany |

### Etap I 2019/20
| Nr | Tytuł |
|---|---|
| zad30 | Odcinki |
| zad31 | Ukryte liczby pierwsze |
| zad32 | XOR |
| zad33 | Król i pionki |
| zad34 | Podział studentów |
| zad35 | Wieże |

### Etap III 2025/26
| Nr | Tytuł |
|---|---|
| zad36 | Kwadrat magiczny |
| zad37 | Liczby Armstronga |
| zad38 | Przesuwanka |
| zad39 | Tautologia |

### Etap III 2024/25
| Nr | Tytuł |
|---|---|
| zad40 | Bieg |
| zad41 | Ciąg |
| zad42 | Skok |
| zad43 | Woda |

### Etap III 2023/24
| Nr | Tytuł |
|---|---|
| zad44 | Ciąg arytmetyczny |
| zad45 | Ogród z lustrami |
| zad46 | Podciąg |
| zad47 | Prostokąty |
| zad48 | Wyrażenie |

### Etap III 2022/23
| Nr | Tytuł |
|---|---|
| zad49 | Sudoku |
| zad50 | Przekątne |
| zad51 | Przedziały |
| zad52 | Rurociąg |
| zad53 | Przelot |

### Etap III 2020/21
| Nr | Tytuł |
|---|---|
| zad54 | Last Digit |
| zad55 | Odd Divisor |
| zad56 | Największy substring |
| zad57 | Ring |
| zad58 | The OR Game |

### Etap III 2018/19
| Nr | Tytuł |
|---|---|
| zad59 | Ostatnia niezerowa cyfra silni |
| zad60 | Super palindromy pierwsze |
| zad61 | Cyfry pierwiastka |
| zad62 | Kwadrat z największą liczbą punktów |
| zad63 | Kolejne jedynki |
| zad64 | Dekompresja |

### Etap III 2017/18
| Nr | Tytuł |
|---|---|
| zad65 | Liczby Armstronga – odwrócenie |
| zad66 | Fibonacci – sumy fragmentów |
| zad67 | Wspólna cyfra |
| zad68 | Skoki po czynnikach pierwszych |
| zad69 | Podział na liczby pierwsze |
| zad70 | Najmniejsza nieosiągalna suma |

Pominięte: etap III 2019/20 (odwołany – COVID); etap I 2017/18 i 2018/19 (według plików to matematyka).

## Status i uwagi
- **Python**: każde rozwiązanie przetestowano na przykładach z treści (a część dodatkowo brute-forcem).
- **C++**: pliki napisano, ale **nie kompilowano ani nie testowano** (w środowisku autora brak `g++`). Mogą wymagać drobnych poprawek.
- **PDF**: brak `pdflatex` – w `docs/` są tylko źródła `.tex` (`pdflatex docs/zadXX.tex`).
- **Notebooki**: nie wygenerowano (opcjonalne).
- Interpretacje niejednoznacznych treści: zad15 – samogłoski a,e,i,o,u,y; zad18 – różne *pozycje* ciągu 1,1,2,3,…; zad37 – `S/10 == n/10`; zad45 – leksykograficznie najmniejsza para; zad47 – przedziały mogą się stykać; zad67/68/70 – wejście zaczyna się od N.
- Ograniczenia: zad22 (C++ do 18 cyfr), zad27 (czysty Python wolny dla 10^9), zad33 (dokładnie Held–Karp dla małych M, inaczej heurystyka), zad46 (C++ tylko wartości < 2^63).
- Źródłowe PDF-y z treściami (`zrodla/`) nie są częścią repo.
