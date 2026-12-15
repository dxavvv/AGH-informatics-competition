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

Numeracja `zadXX` jest globalna (kolejność dodawania). Zadania mają krótkie
angielskie lub polskie nazwy z oryginalnych treści.

### Etap I 2026/2027
| Nr | Tytuł | Status |
|---|---|---|
| zad01 | Fraction | Python przetestowany na przykładzie; C++ niekompilowany |
| zad02 | Lamps | j.w. |
| zad03 | Binary sequences | j.w. |
| zad04 | Trip | j.w. |

### Planowane (kolejne partie)
- Etap I: 2025/26, 2024/25, 2023/24, 2022/23, 2020/21, 2019/20
- Etap III: 2025/26, 2024/25, 2023/24, 2022/23, 2020/21, 2018/19, 2017/18

(Pominięte: etap III 2019/20 – odwołany z powodu COVID; etap I 2017/18 i 2018/19
– według plików to matematyka.)

## Uwagi
- Pliki PDF w `docs/` wymagają `pdflatex`; do czasu skompilowania dostępne są
  tylko źródła `.tex`.
- Źródłowe PDF-y z treściami (`zrodla/`) nie są częścią repo.
