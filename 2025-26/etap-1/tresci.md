# Etap I, 2025/26 — treści zadań

Oryginał (PDF): [tresci.pdf](tresci.pdf). Poniżej treści w wersji tekstowej; rozwiązania w podkatalogach.

## Zadanie 1: Algebraf

Algebraf to łamigłówka arytmetyczna, w której cyfry zastąpiono literami $A,B,\dots$ (różne litery – różne cyfry). Dane jest $N\le10$ równań postaci `ARG1+ARG2=WYNIK`. Cyfry są niezerowe, liter jest co najwyżej 9. Należy wypisać cyfry odpowiadające kolejnym literom alfabetu lub `BRAK`, gdy rozwiązanie nie jest jednoznaczne.

**Przykład:** `ABC+DEF=EGH`, `BCF+FBH=IFE`, `AAA+BBB=CCC` $\Rightarrow$ `123456798`.

## Zadanie 2: Palindrom

W tablicy $N\times N$ ($5\le N\le100$) liter $A..Z$ ukryto palindrom o długości $K\ge5$ (nie będący fragmentem innego) oraz jego kopię. Występuje on w tablicy dokładnie dwa razy, w dowolnych kierunkach (poziomo, pionowo, ukośnie). Należy go wypisać.

**Przykład:** dla tablicy $6\times6$ z treści wynikiem jest `ACFCA`.

## Zadanie 3: Podział

Dany jest ciąg $N$ cyfr ($9\le N\le99$). Tniemy go na co najmniej dwa kawałki będące liczbami pierwszymi, w żadnym kawałku cyfry się nie powtarzają. Należy wypisać minimalną liczbę kawałków lub `BRAK`.

**Przykład:** `1374121319` $\Rightarrow$ `5` (137|41|2|13|19).

## Zadanie 4: Skoczek

Tablica ma $N$ pól ($10\le N\le100$) z napojami energetycznymi $C_i\in[0,9]$. Skoczek zaczyna na pierwszym polu z energią 0, skacze w prawo; skok $i\to j$ kosztuje $j-i$ energii (nie może spaść poniżej 0). Po wylądowaniu (także na starcie) dodaje się napój z danego pola. Należy znaleźć minimalną liczbę skoków do ostatniego pola lub `BRAK`.

**Przykład:** `2 0 3 0 3 0 3 0 0 1` $\Rightarrow$ `4`.
