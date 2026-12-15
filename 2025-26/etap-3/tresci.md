# Etap III, 2025/26 — treści zadań

Oryginał (PDF): [tresci.pdf](tresci.pdf). Poniżej treści w wersji tekstowej; rozwiązania w podkatalogach.

## Zadanie 1: Kwadrat magiczny

Dany jest uszkodzony kwadrat magiczny $N\times N$ ($3\le N\le100$): ktoś zamienił miejscami wartości dwóch pól. Wypisać sumę współrzędnych (wiersz i kolumna, od 0) obu zamienionych pól.

**Przykład:** z treści $\Rightarrow$ `5`.

## Zadanie 2: Liczby Armstronga

Liczba Armstronga jest równa sumie swoich cyfr podniesionych do potęgi równej liczbie cyfr. Liczba *zbliżona* do liczby Armstronga to taka, której ta suma $S$ różni się od niej co najwyżej cyfrą jedności, tj.\ $\lfloor S/10\rfloor=\lfloor n/10\rfloor$ (np.\ 13: $S=10$; 46 nie, bo $S=52$). Policzyć takie liczby mniejsze od $N\le10^{10}$.

**Przykład:** $N=50\Rightarrow$ `15`.

## Zadanie 3: Przesuwanka

Układanka $4\times4$ (15 klocków i puste pole 0). W co najwyżej $k\le10$ ruchach ułożyć klocki tak, by suma czterech środkowych była liczbą pierwszą; spośród rozwiązań wybrać największą sumę. Brak rozwiązania: `0`.

**Przykład:** z treści, $k=5\Rightarrow$ `47`.

## Zadanie 4: Tautologia

Wyrażenia logiczne ze zmiennymi `A`–`F`, operatorami `!`, `\&`, `\^{}` (xor), `|` i nawiasami. Priorytety malejąco: negacja, koniunkcja, xor, alternatywa; negacja prawostronna, reszta lewostronna. Dla $N\le10$ wyrażeń odpowiedzieć `TAK`, jeśli jest tautologią, inaczej `NIE`.

**Przykład:** cztery wyrażenia z treści $\Rightarrow$ `TAK TAK NIE TAK`.
