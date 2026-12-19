# Sudoku Solver in C

Risolutore di griglie Sudoku 9×9 scritto in **C**, realizzato per il corso di **Calcolatori Elettronici** (a.a. 2023/2024, Prof. Alessandro Pellegrini) come Homework.

Il solver combina tecniche euristiche e **backtracking** nel caso non bastino.

## Come funziona

Ogni cella è rappresentata da una struct `casella` che mantiene il valore effettivo e l'array dei candidati ancora possibili (`poss[9]`).

1. **Risoluzione logica (iterativa)** – applicata ciclicamente finché aggiunge nuovi numeri:
   - *Candidate Checking (Naked Singles)*: riempie le celle con un solo candidato e aggiorna riga, colonna e box 3×3.
   - *Place Finding (Hidden Singles)*: assegna un numero quando ha una sola posizione valida in una riga, colonna o box.
   - *Hidden Solo (Pointing Pairs)*: se in un box un candidato compare solo su due celle allineate, lo elimina dal resto della riga o colonna.
2. **Backtracking** – se la logica non basta a completare la griglia, avvia una ricerca ricorsiva fino a trovare una soluzione valida.

## Struttura del progetto

```text
sudoku-solver-c/
├── src/               
│   ├── main.c          Legge l'input (1–4), stampa la griglia e valida il risultato
│   ├── problems.h      Contiene le 4 griglie di test di difficoltà crescente
│   ├── solver.c        Implementazione degli algoritmi di risoluzione
│   └── validator.c     Verifica la correttezza della soluzione
├── .gitignore         
├── LICENSE             
├── Makefile            
└── README.md           
```

## Compilazione ed esecuzione

Richiede `gcc` e `make`.

```bash
make          # compila e genera l'eseguibile ./sudoku
./sudoku 1    # risolve una griglia (sostituisci 1 con un numero da 1 a 4)
```
