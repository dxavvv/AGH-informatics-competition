# Etap III, 2023/24 — treści zadań

Oryginał (PDF): [tresci.pdf](tresci.pdf). Poniżej treści w wersji tekstowej; rozwiązania w podkatalogach.

## Zadanie 1: Ciąg arytmetyczny

Dany jest ciąg $N\le100$ liczb wymiernych (ułamki nieskracalne) będących kolejnymi wyrazami ciągu arytmetycznego, z którego usunięto wyrazy z wnętrza. Odtworzyć usunięte wyrazy tak, by ciąg miał jak najmniej wyrazów.

**Przykład:** `1/2, 3/5, 4/5, 9/10, 11/10, 7/5` $\Rightarrow$ 4 wyrazy: `7/10, 1/1, 6/5, 13/10`.

## Zadanie 2: Ogród z lustrami

Ogród $N\times N$ ($N\le100$) z obustronnymi lustrami `/` i `\textbackslash` w środkach niektórych działek. Wejście od północy w lewym górnym rogu powinno widzieć wyjście od południa w prawym dolnym rogu. Ktoś przestawił jedno lustro (być może zmieniając kąt). Wskazać działkę, z której zabrać lustro, i działkę, na którą je położyć.

**Przykład:** z treści $\Rightarrow$ `0 4` oraz `1 3`.

## Zadanie 3: Podciąg

Z ciągu $N\le100$ liczb naturalnych wybieramy spójny fragment długości $K$ ($1<K<N$) i wstawiamy między elementy $+$ lub $\cdot$ tak, by nie sąsiadowały dwa jednakowe operatory. Szukamy fragmentu, którego wyrażenie jest liczbą pierwszą o największym stosunku (wartość)/$K$; remis – pierwszy od lewej. Brak: `BRAK`.

**Przykład:** `7 8 6 4 7 3` $\Rightarrow$ `7+8*6+4*7` ($=83$, $83/5$).

## Zadanie 4: Prostokąty

Prostokąt to $(a,b,h,w)$: podstawa $[a,b]$, wysokość $h$, koszt malowania $w$. Wybrać prostokąty o maksymalnej łącznej powierzchni, tak aby się nie zachodziły (styk w punkcie dozwolony) i łączny koszt był $\le K$. Wypisać liczbę i numery (od 0) wybranych.

**Przykład:** z treści $\Rightarrow$ `3, 0 2 3`.

## Zadanie 5: Wyrażenie

Wyrażenie z liter $A..Z$ (samogłoski `AEIOUY`), operatorów $+$, $*$ ($*$ ma wyższy priorytet, oba lewostronne) i nawiasów. Wynik $a+b$: dla dwóch samogłosek mniejsza, dla dwóch spółgłosek większa, dla mieszanych – samogłoska. Wynik $a*b$: dla dwóch samogłosek większa, dla dwóch spółgłosek mniejsza, dla mieszanych – spółgłoska. Obliczyć wartość lub wypisać `ERROR` dla niepoprawnego wyrażenia.

**Przykłady:** `B+C+E=E`, `I*J*K=J`, `A+B*` $\Rightarrow$ `ERROR`.
