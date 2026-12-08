# fondc

Esempi e moduli di supporto in linguaggio **C11** per il corso di *Fondamenti di Informatica* (parallelo al repository Python [fondpy](https://github.com/fondinfo/fondpy)).

Compilazione standard usata negli esempi:

```sh
gcc -std=c11 -Wall -Wextra -pedantic file.c -o programma
```

## Struttura

- `c1_basi/` — esempi base in un solo file:
  - `hello.c` — primo programma e compilazione con `gcc`
  - `sentinel.c` — lettura di interi da `stdin` fino a `EOF`
  - `dice.c` — numeri casuali con `srand(time(NULL))` e `rand()`
  - `functions.c` — prototipi, precondizioni con `assert` e passaggio per copia
- `c2_sequenze/` — array, stringhe, stream, moduli e pattern per griglie:
  - `vowels.c` — `read_line` (`strcspn`) e conteggio cifre/vocali con aritmetica ASCII
  - `upper.c` — filtro Unix `stdin → stdout` (`getchar`/`EOF`)
  - `greet.c` — argomenti da riga di comando (`argc`/`argv`), `stderr` e codici di uscita
  - `mylib/` — progetto modulare a tre file (`mylib.h`, `mylib.c`, `main.c`) con *include guard*
  - `pipe_sum/` — dialogo minimale Python ↔ C su `stdin`/`stdout` (`fflush(stdout)` + `subprocess`)
  - `find_area.c` — flood-fill ricorsivo su griglia (versione C di `c11_findarea.py`)
  - `csv_grid.c` — lettura/scrittura di griglie CSV di interi tramite `fscanf` (versione C di `c10_csvfile.py`)
  - `try_out_opts.c` — schema riutilizzabile per suggerimenti/lookahead tramite copia per valore di `struct Game`
- `g2d_svg/` — libreria `g2d_svg.h` / `g2d_svg.c` (`Point`, `Color`) per disegno vettoriale SVG e relativi esempi.
- `fifteen/` — gioco del 15 in C con interfaccia `BoardGame` su `stdin`/`stdout` + bridge Python (`c_boardgame.py`, `c_play.py`, `boardgamegui.py`) e test C/Python.
- `c3_extra/` — approfondimenti opzionali:
  - `pointers.c` — `swap`, parametri di output (`min_max`) e puntatori a `struct` (`->`)
  - `split.c` — divisione *in-place* di una stringa in `char *parts[]`
  - `copy.c` — copia di un file con `argv`, `fopen`, `perror`, `fgetc`/`fputc` e `fclose`
  - `int_list.c` — lista dinamica di interi (`IntList`, `list_append` con `realloc`, `list_free`)
