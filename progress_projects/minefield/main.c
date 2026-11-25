#include <stdio.h>
#include <stdbool.h>

// Macros related to the menu options
#define BEGINNER_DIFF 1
#define INTERMEDIARY_DIFF 2
#define SPECIALIST_DIFF 3

// Macros related to the beginner difficulty
#define BEGINNER_ROWS 9
#define BEGINNER_COLS 9
#define BEGINNER_MINES 10

// Macros related to the intermediary difficulty
#define INTERMEDIARY_ROWS 16
#define INTERMEDIARY_COLS 16
#define INTERMEDIARY_MINES 40

// MAcros related to the specialist difficulty
#define SPECIALIST_ROWS 16
#define SPECIALIST_COLS 25
#define SPECIALIST_MINES 84

// Macros related to the board
#define CELL_HIDDEN '#'
#define MIN_COL_INDEX 1
#define MIN_ROW_INDEX 'A'

void initialize_arrays(int rows, int cols, char board[rows][cols], bool is_mine[rows][cols]);
void print_board(int rows, int cols, char board[rows][cols]);

int main(void) {
	int difficulty = 2;
	int rows = 0;
	int cols = 0;
	int mines = 0;
	do {
		switch (difficulty) {
			case BEGINNER_DIFF:
				rows = BEGINNER_ROWS;
				cols = BEGINNER_COLS;
				mines = BEGINNER_MINES;
				break;
			case INTERMEDIARY_DIFF:
				rows = INTERMEDIARY_ROWS;
				cols = INTERMEDIARY_COLS;
				mines = INTERMEDIARY_MINES;
				break;
			case SPECIALIST_DIFF:
				rows = SPECIALIST_ROWS;
				cols = SPECIALIST_COLS;
				mines = SPECIALIST_MINES;
				break;
			default:
				printf("Invalid difficulty!\n");
		}
	} while (difficulty != BEGINNER_DIFF && difficulty != INTERMEDIARY_DIFF && difficulty != SPECIALIST_DIFF);

	char board[rows][cols];
	bool is_mine[rows][cols];
	initialize_arrays(rows, cols, board, is_mine);

	print_board(rows, cols, board);

	return 0;
}

/********************************************************************************
 * INITIALIZE_ARRAYS: Initialize the board array with the CELL_HIDDEN character *
 *                    and the is_mine array with false.                         *
 ********************************************************************************/
void initialize_arrays(int rows, int cols, char board[rows][cols], bool is_mine[rows][cols]) {
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			board[i][j] = CELL_HIDDEN;
			is_mine[i][j] = false;
		}
	}
}

void print_board(int rows, int cols, char board[rows][cols]) {
	printf("   ");
	for (int i = 0; i < cols; i++) {
		printf("%3.2d", MIN_COL_INDEX + i);
	}
	printf("\n\n");


	for (int i = 0; i < rows; i++) {
		printf("%c  ", MIN_ROW_INDEX + i);
		for (int j = 0; j < cols; j++) {
			printf(" %c ", board[i][j]);
		}
		putchar('\n');
	}
}
