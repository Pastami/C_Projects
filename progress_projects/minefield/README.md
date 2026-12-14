# MINEFIELD

A text-mode minefield game played in the terminal, based on the classic Minesweeper. The player reveals cells and places flags on a board with hidden mines, using moves such as `r C4` and `f B3`, with three predefined difficulties.

## INPUT

- **Main menu:** a number from 1 to 3 (1 - Play, 2 - Rules, 3 - Exit).
- **Difficulty:** a number from 1 to 3 (1 - Beginner, 2 - Intermediary, 3 - Specialist).
- **Move:** the action, the row letter and the column number, with no space between the letter and the number (for example, `r C4` or `f B3`).
     - `R` reveals a cell and `F` flags or unflags a cell.
     - Uppercase and lowercase letters are accepted.
     - Blank spaces before and after each part are ignored.
- Invalid input prints a specific error message and asks for the same input again.

## OUTPUT

- A banner and the main menu, which is printed again after each game or after the rules.
- The rules screen, which explains the goal, the move format and the symbols of the board.
- The board, printed before every move, with the remaining flags counter above it, the column numbers on top and the row letters on the left:
     - `#` hidden cell
     - `.` revealed cell with no adjacent mines
     - `1` to `8` revealed cell with that number of adjacent mines
     - `F` flagged cell
- At the end of the game, the board shows where the mines were:
     - `*` mine
     - `X` mine that the player triggered
     - `!` flag placed on a cell without a mine
     - A flag placed on a cell with a mine stays as `F`.
- A summary with the victory or loss message, the number of performed revelations and the selected difficulty.
- The remaining flags counter starts at the number of mines, decreases when a flag is placed and increases when it is removed. It can become negative and does not tell whether a flag is correct.

## CONCEPTS PUT INTO PRACTICE

- Functions with prototypes, where each function has one responsibility.
- Recursion to reveal the adjacent cells of a cell that has no adjacent mines.
- Variable-length arrays and two-dimensional arrays passed as function parameters, so the state of the game is passed through arrays.
- Loops (`for`, `while` and `do`/`while`), `switch` and `continue`.
- `#define` macros for every constant, such as the difficulties, the symbols and the array indexes.
- Input read character by character with `getchar()`, including the validation of numbers and the cleaning of the input buffer.
- `bool` from `<stdbool.h>` and `toupper()` from `<ctype.h>`.

## HOW TO COMPILE AND RUN

```
gcc -std=c99 -Wall -Wextra -pedantic main.c -o minefield
./minefield
```

## EXAMPLE RUN

The mines are drawn differently on every run, so the board changes each time. This output was made on x86-64, GCC, Linux.

```
=================
    MINEFIELD
=================

Select an option:
1 - Play
2 - Rules
3 - Exit

Option: 1

Select the difficulty:
1 - Beginner
2 - Intermediary
3 - Specialist

Difficulty: 1

Remaining flags: 10

    01 02 03 04 05 06 07 08 09

A   #  #  #  #  #  #  #  #  #
B   #  #  #  #  #  #  #  #  #
C   #  #  #  #  #  #  #  #  #
D   #  #  #  #  #  #  #  #  #
E   #  #  #  #  #  #  #  #  #
F   #  #  #  #  #  #  #  #  #
G   #  #  #  #  #  #  #  #  #
H   #  #  #  #  #  #  #  #  #
I   #  #  #  #  #  #  #  #  #

Enter a move (example: r C4): r Z1
Invalid row! The row must be between A and I!

Enter a move (example: r C4): r e5

Remaining flags: 10

    01 02 03 04 05 06 07 08 09

A   #  #  #  #  #  #  #  #  #
B   #  #  #  2  1  1  2  #  #
C   #  #  2  1  .  .  1  1  1
D   #  #  2  .  .  .  .  .  .
E   #  #  1  .  .  .  .  1  1
F   #  #  1  1  1  1  .  1  #
G   #  #  #  #  #  1  .  1  #
H   #  #  #  #  #  1  1  2  #
I   #  #  #  #  #  #  #  #  #

Enter a move (example: r C4): f a1

Remaining flags: 9

    01 02 03 04 05 06 07 08 09

A   F  #  #  #  #  #  #  #  #
B   #  #  #  2  1  1  2  #  #
C   #  #  2  1  .  .  1  1  1
D   #  #  2  .  .  .  .  .  .
E   #  #  1  .  .  .  .  1  1
F   #  #  1  1  1  1  .  1  #
G   #  #  #  #  #  1  .  1  #
H   #  #  #  #  #  1  1  2  #
I   #  #  #  #  #  #  #  #  #

Enter a move (example: r C4): r i1

Remaining flags: 9

    01 02 03 04 05 06 07 08 09

A   F  #  #  #  #  #  #  #  #
B   #  #  #  2  1  1  2  #  #
C   #  #  2  1  .  .  1  1  1
D   #  #  2  .  .  .  .  .  .
E   #  #  1  .  .  .  .  1  1
F   1  1  1  1  1  1  .  1  #
G   .  .  .  1  #  1  .  1  #
H   .  .  .  1  1  1  1  2  #
I   .  .  .  .  .  .  1  #  #

Enter a move (example: r C4): r i9

Remaining flags: 9

    01 02 03 04 05 06 07 08 09

A   !  #  #  #  *  #  #  *  #
B   #  #  *  2  1  1  2  *  #
C   #  *  2  1  .  .  1  1  1
D   #  #  2  .  .  .  .  .  .
E   #  *  1  .  .  .  .  1  1
F   1  1  1  1  1  1  .  1  *
G   .  .  .  1  *  1  .  1  #
H   .  .  .  1  1  1  1  2  #
I   .  .  .  .  .  .  1  *  X

You lost...
Performed revelations: 3
Difficulty: beginner

Select an option:
1 - Play
2 - Rules
3 - Exit

Option: 3

Thanks for playing!
```

## KNOWN LIMITATIONS

- **No pointers or global variables:** since a function returns a single value and the program does not use pointers or global variables, the state of the game is passed through array parameters.
- **Mine placement depends on the platform:** the mines are different on every run, but the sequence produced by `rand()` depends on the platform. Two runs started in the same second also produce the same board.
- **No way to quit a game in progress:** a game only ends with a victory or a loss.
- **Rules only in the main menu:** the rules cannot be opened during a game.
- **Blank spaces only:** only spaces are ignored in the input; tabs are not.
- **End of input is not handled:** if the input ends (for example, with Ctrl+D), the program keeps waiting for input forever.
