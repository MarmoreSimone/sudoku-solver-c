# Sudoku Solver in C

Risolutore di griglie Sudoku 9×9 scritto in **C**, basato su una combinazione di tecniche deduttive di logica e un fallback di ricerca tramite **backtracking**.

## Contesto del progetto

* **Corso:** Calcolatori Elettronici
* **Docente:** Alessandro Pellegrini
* **Anno accademico:** 2023/2024
* **Tipologia:** Homework 1 

## Algoritmi implementati

Il programma rappresenta ogni cella della griglia con una struct `casella` che memorizza il valore effettivo e l'array dei candidati ancora ammissibili (`poss[9]`). La risoluzione avviene in due fasi:

1. **Risoluzione logica iterativa:** applica ciclicamente (finché la somma dei valori nella griglia continua a crescere) le seguenti tecniche:
   * **Candidate Checking (Naked Singles):** assegna una cella quando le rimane un solo valore possibile, aggiornando i candidati della sua riga, colonna e regione 3×3.
   * **Place Finding (Hidden Singles):** verifica se un candidato può essere inserito in una sola posizione all'interno di una riga, di una colonna o di una regione 3×3.
   * **Hidden Solo (Pointing Pairs):** all'interno di una regione 3×3, se un numero compare come candidato solo in due celle allineate sulla stessa riga o colonna, lo elimina come candidato dalle altre celle della stessa riga/colonna negli altri riquadri.
2. **Backtracking:** se le tecniche deduttive non bastano a completare la griglia, viene eseguita una ricerca ricorsiva con backtracking fino a trovare una configurazione valida.

## Struttura del repository

* `Makefile` – Compilazione del progetto con flag `-Wall -Wextra -Wpedantic -g`.
* `src/main.c` – Gestisce l'input da riga di comando (indice della griglia `[1, 4]`), la stampa e la validazione della soluzione.
* `src/problems.h` – Contiene 4 griglie di test di difficoltà crescente.
* `src/solver.c` – Implementazione degli algoritmi di risoluzione.
* `src/validator.c` – Verifica la correttezza della griglia risolta.

## Compilazione ed esecuzione

### Prerequisiti
* `gcc` (o un altro compilatore C compatibile)
* `make`

### 1. Compilare il programma
Dalla cartella principale del repository, esegui:

```bash
make
```

Questo comando genererà l'eseguibile `sudoku`.

### 2. Eseguire il risolutore
Passa come argomento da riga di comando un numero da `1` a `4` per selezionare una delle quattro griglie di difficoltà crescente definite in `src/problems.h`:

```bash
./sudoku 1
./sudoku 2
./sudoku 3
./sudoku 4
```

Il programma risolverà la griglia scelta, stamperà il risultato a schermo e verificherà la validità della soluzione tramite `validator.c`.

