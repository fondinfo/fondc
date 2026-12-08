Mini-libreria g2d_svg in C (uscita diretta SVG)

File inclusi:
- g2d_svg.h  : interfaccia minimale con struct Point e Color (canvas, colore/spessore, figure, testo, chiusura)
- g2d_svg.c  : implementazione che scrive direttamente un file SVG (o stdout se filename e' "-" o NULL)
- esempio.c  : esempio multi-file con ricorsione e generazione di esempio.svg

Compilazione senza Makefile:
  gcc -std=c11 -Wall -Wextra -pedantic esempio.c g2d_svg.c -o esempio

Esecuzione:
  ./esempio

Convenzioni:
- width == 0 : figura piena (fill)
- width > 0  : contorno con spessore indicato (stroke-width)
- Nessun uso di malloc o puntatori complessi (solo struct Point e Color per valore).
