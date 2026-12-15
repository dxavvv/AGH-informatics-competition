# Etap I, 2024/25 — treści zadań

Oryginał (PDF): [tresci.pdf](tresci.pdf). Poniżej treści w wersji tekstowej; rozwiązania w podkatalogach.

## Zadanie 1: Number of islands

Dana jest siatka $m\times n$ ($m,n\le500$) z polami morza (`s`) i lądu (`l`). Ruch to przejście na sąsiednie (4 kierunki) pole lądu lub wyjście poza obszar z pola brzegowego. Należy policzyć pola lądu, z których nie można wyjść poza obszar.

**Przykład:** siatka $4\times4$ z treści $\Rightarrow$ `1`.

## Zadanie 2: Square flips

Mamy $n$ klocków ($n\le10^5$) opisanych napisem z `b`/`w`. W jednym kroku odwracamy $K$ kolejnych klocków. Wyznaczyć minimalną liczbę kroków, po których wszystkie klocki są białe, lub $-1$.

**Przykład:** `8 3 bbbwbwwb` $\Rightarrow$ `3`.

## Zadanie 3: Uncrossed lines

Dane są tablice $T_1,T_2$ ($n_1,n_2\le500$). Łączymy odcinkami równe liczby $T_1[i]=T_2[j]$ tak, by odcinki się nie przecinały i nie dzieliły końców. Wyznaczyć największą liczbę odcinków.

**Przykład:** `1 3 7 1 7 5` i `1 9 2 5 1` $\Rightarrow$ `2`.

## Zadanie 4: Maximal dot product

Dane są tablice `nums1`, `nums2` ($\le500$ elementów, wartości z $[-1000,1000]$). Znaleźć największy iloczyn skalarny niepustych podciągów o tej samej długości.

**Przykłady:** `2 1 -2 5` i `3 0 -6` $\Rightarrow$ `18`; `-1 -1` i `1 1` $\Rightarrow$ `-1`.
