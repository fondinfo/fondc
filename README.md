# fondc

Esempi e moduli di supporto in linguaggio **C11** per il corso di *Fondamenti di Informatica* (parallelo al repository Python [fondpy](https://github.com/fondinfo/fondpy)).

Compilazione standard usata negli esempi:

```sh
gcc -std=c11 -Wall -Wextra -pedantic file.c -o programma
```

## Struttura

- `c1_basi/` — esempi base in un solo file (tipi numerici, `scanf`/`printf`, cicli, funzioni, `assert`).
- `c2_sequenze/` — array, stringhe, stream/file e pattern riutilizzabili per i puzzle su griglia:
  - `find_area.c` — flood-fill ricorsivo su griglia (versione C di `c11_findarea.py`)
  - `csv_grid.c` — lettura/scrittura di griglie CSV di interi tramite `fscanf` (versione C di `c10_csvfile.py`)
  - `try_out_opts.c` — schema riutilizzabile per suggerimenti/lookahead tramite copia per valore di `struct Game`
- `g2d_svg/` — libreria `g2d_svg.h` / `g2d_svg.c` per disegno vettoriale SVG e relativi esempi.
- `fifteen/` — gioco del 15 in C con interfaccia `BoardGame` su `stdin`/`stdout` + bridge Python (`c_boardgame.py`, `c_play.py`, `boardgamegui.py`) e test C/Python.
- `c3_extra/` — approfondimenti opzionali (puntatori, memoria dinamica, ecc.).
