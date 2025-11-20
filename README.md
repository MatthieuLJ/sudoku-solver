This is some old code I wrote to solve the sudoku

It is in C, runs from the command line and just takes the current grid as one line of numbers (0 for an empty cell).

For example:
```
 ./s 095000000800300109103058000407100000030000070000007301000810607609002003000000510
```

This solver only uses logic to find the solution, no brute force. The logs it prints out are not super human friendly,
but they attempt to show how it is progressing in finding solutions.
