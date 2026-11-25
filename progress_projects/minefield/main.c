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

// Macros related to the specialist difficulty
#define SPECIALIST_ROWS 16
#define SPECIALIST_COLS 25
#define SPECIALIST_MINES 84

// Macros related to the board
#define CELL_HIDDEN '#'
#define MIN_COL_INDEX 1
#define MIN_ROW_INDEX 'A'

// Macros related to the READ_NUMBER funtion
#define DIGIT_MIN '0'
#define DIGIT_MAX '9'
#define NUMBER_MAX 32767
#define INVALID_NUMBER (-1)

void initialize_arrays(int rows, int cols, char board[rows][cols], bool is_mine[rows][cols]);
void print_board(int rows, int cols, char board[rows][cols]);
int read_number(void);
void clean_buffer(void);

int main(void) {
	// Initialize the variables with INVALID_NUMBER as a sentinel value
	int diff = INVALID_NUMBER;
	int rows = INVALID_NUMBER;
	int cols = INVALID_NUMBER;
	int mines = INVALID_NUMBER;
	do {
		printf("Select the difficulty:\n");
		printf("1 - Beginner\n");
		printf("2 - Intermediary\n");
		printf("3 - Specialist\n\n");

		printf("Difficulty: ");
		diff = read_number();

		switch (diff) {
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
				printf("Invalid difficulty!\n\n");
		}
	} while (diff != BEGINNER_DIFF && diff != INTERMEDIARY_DIFF && diff != SPECIALIST_DIFF);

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
}

/****************************************************************************************
 * READ_NUMBER: Read each digit of a number with char type and assemble an int number,  *
 *              then return the number. If the input is invalid, return INVALID_NUMBER. *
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
		return INVALID_NUMBER;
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
		// return INVALID_NUMBER
		if (number > max_accumulated) {
			clean_buffer();

			return INVALID_NUMBER;
		}

		number = number * 10 + digit;

		ch = getchar();
	}

	// If the next character is not the newline, the input is invalid
	if (ch != '\n') {
		clean_buffer();

		return INVALID_NUMBER;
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
