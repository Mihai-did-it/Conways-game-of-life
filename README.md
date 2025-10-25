# Conway's Game of Life

This program simulates Conway's Game of Life. It creates a grid-based universe where cells evolve based on their neighbors. You can run it with fancy ncurses visualization or just do silent computations - your choice.

## Building

First navigate to the project directory, then:

```bash
make clean
make
```

## Running

```bash
./life -i [input file] [options]
```

If no input file is specified, the program reads from stdin.

## Options

- **`-t`** : Toroidal universe mode. The grid wraps around edges, so cells on the left edge are neighbors with cells on the right edge (and top/bottom wrap similarly).

- **`-s`** : Silent mode. Disables ncurses visualization - no fancy screen output. Useful if you just want the computation.

- **`-n generations`** : Number of generations to simulate. Default is 100.

- **`-i input`** : Input file to read initial cell positions from. Default is stdin. Format is pairs of row/col coordinates marking live cells.

- **`-o output`** : Output file for the final universe state. Default is stdout. Live cells are shown as 'o' and dead cells as '.'.

## Input Format

The input file should start with two integers: the number of rows and columns in the universe. Then each subsequent line contains row/column pairs (space-separated) for cells that start alive.
