# Etap III, 2024/25 — treści zadań

Oryginał (PDF): [tresci.pdf](tresci.pdf). Poniżej treści w wersji tekstowej; rozwiązania w podkatalogach.

## Zadanie 1: Bieg

Graf nieskierowany ($V\le500$, $E\le5000$) z czasami przejścia $w$ minut. We wioskach o numerach podzielnych przez 7 jest napój: po jego wypiciu czas dalszej drogi skraca się 10-krotnie (kolejne napoje nic nie zmieniają). Wyznaczyć najkrótszy czas z $s$ do $t$ z dokładnością do 0,1 minuty.

**Przykład:** z treści $\Rightarrow$ `16.3`.

## Zadanie 2: Ciąg

Dany jest ciąg $N\le100$ liczb pierwszych z $[2,10^{18}]$. Podzielić go na kawałki (kolejne elementy) tak, by ich sumy tworzyły rosnący ciąg geometryczny o co najmniej 3 wyrazach. Gdy podziałów jest wiele, wybrać ten o najmniejszym ilorazie. Wypisać dwa pierwsze wyrazy ciągu lub `BRAK`.

**Przykład:** z treści $\Rightarrow$ `8 12` (ciąg 8, 12, 18, 27).

## Zadanie 3: Skok

Poprzeczkę można ustawić na wysokość $1..H$ ($150\le H\le250$); zawodnik ma co najwyżej $N<20$ nieudanych prób (zrzutek). Wyznaczyć minimalną liczbę skoków w najgorszym przypadku potrzebną do ustalenia maksymalnej pokonywalnej wysokości.

**Przykład:** `200 2` $\Rightarrow$ `20`.

## Zadanie 4: Woda

Pojemniki o pojemnościach $C_1>\dots>C_N$ ($3\le N\le6$, $C_i\le100$); pierwszy jest pełny, reszta pusta. Przelewamy wodę z jednego pojemnika do drugiego, aż źródło będzie puste lub cel pełny. Chcemy, by w pewnym pojemniku było dokładnie 1 litr, minimalizując łączną liczbę przelanych litrów, w co najwyżej 8 przelaniach. Brak: `BRAK`.

**Przykład:** `20 12 7 2` $\Rightarrow$ `15`.
