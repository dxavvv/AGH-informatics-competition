# Etap I, 2026/27 — treści zadań

Oryginał (PDF): [tresci.pdf](tresci.pdf). Poniżej treści w wersji tekstowej; rozwiązania w podkatalogach.

## Zadanie 1: Fraction

Dany jest ułamek $\frac{L}{M}$ ($1\le L<M\le 100$). Należy znaleźć najmniejszy
ułamek $\frac{A}{B}>\frac{L}{M}$, którego rozwinięcie dziesiętne ma dokładnie
$P$ miejsc przed okresem i dokładnie $Q$ miejsc w okresie ($0\le P,Q\le 10$).
Wynik ma być w postaci nieskracalnej.

**Przykład:** dla `1 4` i `1 1` wynikiem jest `23 90`
($0,2(5)$).

## Zadanie 2: Lamps

Aleja ma $N$ latarni ($3\le N\le100$), każda z 256 diod LED o mocy 1 W.
Dane jest, ile diod w każdej latarni jest uszkodzonych ($\le 50$).
Można wyłączyć latarnie, ale nie więcej niż dwie kolejne. Należy obliczyć
maksymalne ograniczenie poboru mocy.

**Przykład:** dla `10` i `28 20 30 20 29 28 21 30 20 18`
wynikiem jest `1637`.

## Zadanie 3: Binary sequences

Dla $N$ liczb ($3\le N\le50$, wartości $1$–$255$) tworzymy ich zapisy binarne.
Zapisy umieszczamy w tablicy z dowolnymi przesunięciami, pod warunkiem że na
żadnej pozycji nie ma więcej niż jednej jedynki. Należy wyznaczyć minimalną
długość tablicy; jeśli przekracza 64, wypisać `BRAK`.

**Przykład:** dla `17 9 4` wynikiem jest `6`.

## Zadanie 4: Trip

Dany jest nieskierowany graf ważony ($V\le100$ wierzchołków, wagi $\le200$,
wagi krawędzi parami różne) oraz wierzchołki $s$ i $d$. Należy znaleźć ścieżkę
z $s$ do $d$ o najmniejszej sumie wag, w której wagi kolejnych krawędzi
*ściśle maleją*. Jeśli ścieżki nie ma, wypisać `BRAK`.

**Przykład:** dla grafu z treści wynikiem jest `113`
(krawędzie 31, 29, 23, 17, 13).
