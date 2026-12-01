#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>

// Difficulty options
#define BEGINNER_DIFF 1
#define INTERMEDIARY_DIFF 2
#define SPECIALIST_DIFF 3

// Quantity of rows, columns, and mines of each difficulty
#define BEGINNER_ROWS 9
#define BEGINNER_COLS 9
#define BEGINNER_MINES 10
#define INTERMEDIARY_ROWS 16
#define INTERMEDIARY_COLS 16
#define INTERMEDIARY_MINES 40
#define SPECIALIST_ROWS 16
#define SPECIALIST_COLS 25
#define SPECIALIST_MINES 84

#define CELL_HIDDEN '#'

// Minimum row and column indexes
#define MIN_ROW_INDEX 'A'
#define MIN_COL_INDEX 1

// Indexes of each value of the move and diff arrays
#define ACT_INDEX 0
#define MINE_INDEX 0
#define ROW_INDEX 1
#define COL_INDEX 2

// Length of the move and difficulty arrays
#define MOVE_LEN 3
#define DIFF_LEN 3

#define DIGIT_MIN '0'
#define DIGIT_MAX '9'
#define NUMBER_MAX 32767
#define INVALID_INPUT (-1) // This program does not use negative numbers, so the invalid input can be a negative number

bool read_diff(int n, int diff[n]);

void initialize_arrays(int rows, int cols, char board[rows][cols], bool is_mine[rows][cols]);
void print_board(int rows, int cols, char board[rows][cols]);

void read_move(int n, int move[n]);
bool validate_move(int rows, int cols, int n, int move[n]);

int read_number(void);
void clean_buffer(void);

int main(void) {
	printf("=================\n");
	printf("    MINEFIELD    \n");
	printf("=================\n\n");

	printf("Select the difficulty:\n");
	printf("1 - Beginner\n");
	printf("2 - Intermediary\n");
	printf("3 - Specialist\n\n");
	int diff[DIFF_LEN];
	// Read and validate the difficulty input
	do {
		printf("Difficulty: ");
	} while (!read_diff(DIFF_LEN, diff));
	putchar('\n');

	// Assign the number of rows, columns and mines to improve code readability
	int rows = diff[ROW_INDEX];
	int cols = diff[COL_INDEX];
	int mines = diff[MINE_INDEX];

	// Initialize the board and is_mine arrays
	char board[rows][cols];
	bool is_mine[rows][cols];
	initialize_arrays(rows, cols, board, is_mine);

	print_board(rows, cols, board);

	int move[MOVE_LEN];
	// Read and validate the move input
	do {
		printf("Enter a move (example: r F10): ");
		read_move(MOVE_LEN, move);
	} while (!validate_move(rows, cols, MOVE_LEN, move));
	// Convert the positions to the indexes of the row and column
	move[ROW_INDEX] -= MIN_ROW_INDEX;
	move[COL_INDEX] -= MIN_COL_INDEX;

	return 0;
}

/*************************************************************************************
 * READ_DIFF: Call read_number() to read the difficulty and validate it in a switch. *
 *            If the difficulty is invalid, print an error message and return false; *
 *            if it is valid, store the number of rows, columns and mines in the     *
 *            diff array and return true.                                            *
 *************************************************************************************/
bool read_diff(int n, int diff[n]) {
	int difficulty = read_number();

	// Assign and validate the difficulty input
	switch (difficulty) {
		case BEGINNER_DIFF:
			diff[ROW_INDEX] = BEGINNER_ROWS;
			diff[COL_INDEX] = BEGINNER_COLS;
			diff[MINE_INDEX] = BEGINNER_MINES;
			break;
		case INTERMEDIARY_DIFF:
			diff[ROW_INDEX] = INTERMEDIARY_ROWS;
			diff[COL_INDEX] = INTERMEDIARY_COLS;
			diff[MINE_INDEX] = INTERMEDIARY_MINES;
			break;
		case SPECIALIST_DIFF:
			diff[ROW_INDEX] = SPECIALIST_ROWS;
			diff[COL_INDEX] = SPECIALIST_COLS;
			diff[MINE_INDEX] = SPECIALIST_MINES;
			break;
		default:
			printf("Invalid difficulty!\n\n");
			return false;
	}
	return true;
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

/*************************************************************************************
 * PRINT_BOARD: Print the row and column indexes and the current state of the board. *
 *************************************************************************************/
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
	putchar('\n');
}

/***********************************************************************************
 * READ_MOVE: Initialize the move array with INVALID_INPUT, then assign the action *
 *            and row positions in uppercase form, and finally assign the column   *
 *            position with read_number(). If the for loop encounters a newline    *
 *            character in the input, return.                                      *
 ***********************************************************************************/
void read_move(int n, int move[n]) {
	// Initialize the array
	for (int i = 0; i < n; i++) {
		move[i] = INVALID_INPUT;
	}

	// Read the action and row input
	for (int i = ACT_INDEX; i <= ROW_INDEX; i++) {
		int ch = getchar();

		// Skip blank spaces
		while (ch == ' ') {
			ch = getchar();
		}

		if (ch == '\n') {
			return;
		}

		move[i] = toupper((unsigned char) ch);
	}

	// Read the column input
	move[COL_INDEX] = read_number();
}

/********************************************************************************
 * VALIDATE_MOVE: Validate the positions stored in the move array; return false *
 *                and print an error message if any position is invalid, or     *
 *                true if all are valid.                                        *
 ********************************************************************************/
bool validate_move(int rows, int cols, int n, int move[n]) {
	// Validate the action and row input
	if (move[ACT_INDEX] == INVALID_INPUT) {
		printf("Empty action!\n\n");
		return false;
	} else if (move[ROW_INDEX] == INVALID_INPUT) {
		printf("Empty row!\n\n");
		return false;
	} else if (move[ACT_INDEX] != 'R' && move[ACT_INDEX] != 'F') {
		printf("The first character must be \"R\" or \"F\"!\n\n");
		return false;
	} else if (move[ROW_INDEX] < MIN_ROW_INDEX || move[ROW_INDEX] > MIN_ROW_INDEX + rows - 1) {
		printf("Invalid row! The row must be between %c and %c!\n\n", MIN_ROW_INDEX, MIN_ROW_INDEX + rows - 1);
		return false;
	}

	// Validate the column input
	if (move[COL_INDEX] < MIN_COL_INDEX || move[COL_INDEX] > MIN_COL_INDEX + cols - 1) {
		printf("Invalid or empty column! The column must be between %d and %d\n\n", MIN_COL_INDEX, MIN_COL_INDEX + cols - 1);
		return false;
	}

	return true;
}

/****************************************************************************************
 * READ_NUMBER: Read each digit of a number with char type and assemble an int number,  *
 *              then return the number. If the input is invalid, return INVALID_INPUT. *
 ****************************************************************************************/
int read_number(void) {
	char ch = getchar();

	char sign = 0;
	// If the number has a '-' sign, it is assigned to the variable sign.
	// Then getchar() reads another character and the character is assigned to ch
	if (ch == '-') {
		sign = ch;

		ch = getchar();
	}

	// If the next character is the newline, the input is invalid
	if (ch == '\n') {
		return INVALID_INPUT;
	}

	int number = 0;
	// Assemble the number
	while (DIGIT_MIN <= ch && ch <= DIGIT_MAX) {
		int digit = ch - DIGIT_MIN;

		// Calculate the maximum value that the variable number can have
		// before it exceeds the value of NUMBER_MAX
		int max_accumulated = (NUMBER_MAX - digit) / 10;

		// If number is bigger than max_accumulated, it will exceed
		// NUMBER_MAX in the next operation. Call clean_buffer() and
		// return INVALID_INPUT
		if (number > max_accumulated) {
			clean_buffer();

			return INVALID_INPUT;
		}

		number = number * 10 + digit;

		ch = getchar();
	}

	// If the next character is not the newline, the input is invalid
	if (ch != '\n') {
		clean_buffer();

		return INVALID_INPUT;
	}

	// If the value of sign is '-', return the negative value of number
	if (sign == '-') {
		return -number;
	}

	return number;
}

/******************************************************************************
 * CLEAN_BUFFER: Discard the remaining input including the newline character. *
 ******************************************************************************/
void clean_buffer(void) {
	while (getchar() != '\n') {
		;
	}
}
