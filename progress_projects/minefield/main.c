#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

// Menu options
#define PLAY 1
#define RULES 2
#define EXIT 3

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

// Possible actions
#define REVEAL 'R'
#define FLAG 'F'

// Characters that represent the cells
#define CELL_HIDDEN '#'
#define CELL_REVEALED '.'
#define CELL_FLAGGED 'F'
#define CELL_TRIGGERED_MINE 'X'
#define CELL_MINE '*'
#define CELL_WRONG_FLAG '!'

// Minimum row and column indexes
#define MIN_ROW_INDEX 'A'
#define MIN_COL_INDEX 1

// Indexes of each value of the move and diff arrays
#define ACT_INDEX 0
#define MINE_INDEX 0
#define ROW_INDEX 1
#define COL_INDEX 2
#define DIFF_INDEX 3

// Length of the move and difficulty arrays
#define MOVE_LEN 3
#define DIFF_LEN 4

#define ADJACENT_RADIUS 1 // The adjacent cells around the move

// Minimum and maximum digit characters
#define DIGIT_MIN '0'
#define DIGIT_MAX '9'

#define NUMBER_MAX 32767 // The maximum accepted by a 16-bit integer
#define INVALID_INPUT (-1) // This program does not use negative numbers, so the invalid input can be a negative number

int read_option(void);
void play(void);
void print_rules(void);

bool read_diff(int n, int diff[n]);

void initialize_arrays(int rows, int cols, char board[rows][cols], bool is_mine[rows][cols]);
void print_board(int rows, int cols, char board[rows][cols], int remaining_flags);

void read_move(int n, int move[n]);
bool validate_move(int rows, int cols, char board[rows][cols], int n, int move[n]);

void draw_mines(int rows, int cols, bool is_mine[rows][cols], int mine_counter, int first_move_row, int first_move_col);

int reveal_cell(int rows, int cols, char board[rows][cols], bool is_mine[rows][cols], int move_row, int move_col);
int flag_cell(int rows, int cols, char board[rows][cols], int move_row, int move_col);
int adjacent_mine_counter(int rows, int cols, bool is_mine[rows][cols], int move_row, int move_col);

void reveal_mines(int rows, int cols, char board[rows][cols], bool is_mine[rows][cols], int move_row, int move_col);

void print_summary(bool victory, int reveal_move_counter, int difficulty);

int read_number(void);
char skip_spaces(char ch);
void clean_buffer(void);

int main(void) {
	printf("=================\n");
	printf("    MINEFIELD    \n");
	printf("=================\n\n");

	// Initialize the random number generator
	srand((unsigned) time(NULL));

	int option = 0;
	do {
		printf("Select an option:\n");
		printf("1 - Play\n");
		printf("2 - Rules\n");
		printf("3 - Exit\n\n");
		do {
			printf("Option: ");
			option = read_option();
		} while (option == INVALID_INPUT);

		putchar('\n');
		switch (option) {
			case PLAY:
				play();
				break;
			case RULES:
				print_rules();
				break;
			case EXIT:
				printf("Thanks for playing!\n");
				break;
		}
	} while (option != EXIT);

	return 0;
}

/***********************************************
 * PRINT_RULES: Print the rules of the game.   *
 ***********************************************/
void print_rules(void) {
	printf("RULES\n\n");

	printf("Goal: reveal all the cells that do not have a mine.\n\n");

	printf("Move: type the action, the row letter and the column number.\n");
	printf("  R - reveal a cell (example: r C4)\n");
	printf("  F - flag or unflag a cell (example: f B3)\n");
	printf("Uppercase and lowercase letters are accepted.\n\n");

	printf("Symbols:\n");
	printf("  #  hidden cell\n");
	printf("  .  revealed cell with no adjacent mines\n");
	printf("  1 to 8  number of adjacent mines\n");
	printf("  F  flagged cell\n");
	printf("  *  mine (shown only at the end of the game)\n");
	printf("  X  mine that you triggered\n");
	printf("  !  flag placed on a cell without a mine\n\n");

	printf("The first reveal is always safe, and so are its adjacent cells.\n");
	printf("Revealing a cell with no adjacent mines reveals its adjacent cells too.\n");
	printf("A flagged cell cannot be revealed. Unflag it first.\n");
	printf("The remaining flags counter starts at the number of mines and\n");
	printf("can become negative. It does not tell whether a flag is correct.\n\n");

	printf("You win when all the cells without mines are revealed.\n");
	printf("You lose when you reveal a mine.\n\n");
}

/***********************************************************************************
 * READ_OPTION: Read a menu option. Return INVALID_INPUT if the input is invalid   *
 *              or return the option value if it is valid.                         *
 ***********************************************************************************/
int read_option(void) {
	int option = read_number();

	if (option < PLAY || option > EXIT) {
		printf("Invalid option!\n\n");
		return INVALID_INPUT;
	}

	return option;
}

/*************************************
 * PLAY: Play a game of minefield.   *
 *************************************/
void play(void) {
	printf("Select the difficulty:\n");
	printf("1 - Beginner\n");
	printf("2 - Intermediary\n");
	printf("3 - Specialist\n\n");

	// Read and validate the difficulty input
	int diff[DIFF_LEN];
	do {
		printf("Difficulty: ");
	} while (!read_diff(DIFF_LEN, diff));

	// Assign the number of rows, columns and mines to improve code readability
	int rows = diff[ROW_INDEX];
	int cols = diff[COL_INDEX];
	int mines = diff[MINE_INDEX];

	// Initialize the board and is_mine arrays
	char board[rows][cols];
	bool is_mine[rows][cols];
	initialize_arrays(rows, cols, board, is_mine);

	// Number of remaining flags
	int remaining_flags = mines;

	// Store the move action, row and column
	int move_act = 0;
	int move_row = 0;
	int move_col = 0;

	// Count the number of performed revelations
	int reveal_move_counter = 0;

	// Indicate whether mines were drawn
	bool mines_drawn = false;

	// Total of cells without mines
	int total_safe_cells = rows * cols - mines;

	// Number of revealed cells
	int reveal_counter = 0;

	// End the game if victory or loss is true
	bool victory = false;
	bool loss = false;
	do {
		print_board(rows, cols, board, remaining_flags);

		int move[MOVE_LEN];
		// Read and validate the move input
		do {
			printf("Enter a move (example: r C4): ");
			read_move(MOVE_LEN, move);
		} while (!validate_move(rows, cols, board, MOVE_LEN, move));

		// Convert the positions to the indexes of the row and column and
		// assign the act, row and column to improve code readability
		move_act = move[ACT_INDEX];
		move_row = move[ROW_INDEX] - MIN_ROW_INDEX;
		move_col = move[COL_INDEX] - MIN_COL_INDEX;

		if (move_act == REVEAL) {
			reveal_move_counter++;

			// Draw the mines if it is not drawn yet
			if (!mines_drawn) {
				draw_mines(rows, cols, is_mine, mines, move_row, move_col);
				mines_drawn = true;
			}

			// Assign true to loss and continue to the next iteration
			// if the move cell is a mine
			if (is_mine[move_row][move_col]) {
				loss = true;
				continue;
			}

			reveal_counter += reveal_cell(rows, cols, board, is_mine, move_row, move_col);

			// End the game if all the cells without mines were revealed
			if (reveal_counter == total_safe_cells) {
				victory = true;
			}
		} else if (move_act == FLAG) {
			remaining_flags += flag_cell(rows, cols, board, move_row, move_col);
		}
	} while (!victory && !loss);

	reveal_mines(rows, cols, board, is_mine, move_row, move_col);
	print_board(rows, cols, board, remaining_flags);
	print_summary(victory, reveal_move_counter, diff[DIFF_INDEX]);
}

/***************************************************************************************
 * READ_DIFF: Call read_number() to read the difficulty and validate it in a switch.   *
 *            If the difficulty is invalid, print an error message and return false;   *
 *            if it is valid, store the number of rows, columns and mines in the       *
 *            diff array and return true.                                              *
 ***************************************************************************************/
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

	diff[DIFF_INDEX] = difficulty;

	return true;
}

/**********************************************************************************
 * INITIALIZE_ARRAYS: Initialize the board array with the CELL_HIDDEN character   *
 *                    and the is_mine array with false.                           *
 **********************************************************************************/
void initialize_arrays(int rows, int cols, char board[rows][cols], bool is_mine[rows][cols]) {
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			board[i][j] = CELL_HIDDEN;
			is_mine[i][j] = false;
		}
	}
}

/******************************************************************************************
 * PRINT_BOARD: Print the number of remaining flags, the row and column indexes and the   *
 *              current state of the board.                                               *
 ******************************************************************************************/
void print_board(int rows, int cols, char board[rows][cols], int remaining_flags) {
	printf("\nRemaining flags: %d\n\n", remaining_flags);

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

/*************************************************************************************
 * READ_MOVE: Initialize the move array with INVALID_INPUT, then assign the action   *
 *            and row positions in uppercase form, and finally assign the column     *
 *            position with read_number(). If the for loop encounters a newline      *
 *            character in the input, return.                                        *
 *************************************************************************************/
void read_move(int n, int move[n]) {
	// Initialize the array
	for (int i = 0; i < n; i++) {
		move[i] = INVALID_INPUT;
	}

	// Read the action and row input
	for (int i = ACT_INDEX; i <= ROW_INDEX; i++) {
		int ch = getchar();

		ch = skip_spaces(ch);

		if (ch == '\n') {
			return;
		}

		move[i] = toupper((unsigned char) ch);
	}

	// Read the column input
	move[COL_INDEX] = read_number();
}

/*****************************************************************************************
 * VALIDATE_MOVE: Validate the positions stored in the move array and the move cell      *
 *                in the board array; return false and print an error message if any     *
 *                position or cell is invalid, or return true if the positions and the   *
 *                cell are valid.                                                        *
 *****************************************************************************************/
bool validate_move(int rows, int cols, char board[rows][cols], int n, int move[n]) {
	int move_act = move[ACT_INDEX];
	int move_row = move[ROW_INDEX];
	int move_col = move[COL_INDEX];

	// Validate the action and row input
	if (move_act == INVALID_INPUT) {
		printf("Empty action!\n\n");
		return false;
	} else if (move_row == INVALID_INPUT) {
		printf("Empty row!\n\n");
		return false;
	} else if (move_act != REVEAL && move_act != FLAG) {
		printf("The first character must be \"R\" or \"F\"!\n\n");
		return false;
	} else if (move_row < MIN_ROW_INDEX || move_row > MIN_ROW_INDEX + rows - 1) {
		printf("Invalid row! The row must be between %c and %c!\n\n", MIN_ROW_INDEX, MIN_ROW_INDEX + rows - 1);
		return false;
	}

	// Validate the column input
	if (move_col < MIN_COL_INDEX || move_col > MIN_COL_INDEX + cols - 1) {
		printf("Invalid or empty column! The column must be between %d and %d!\n\n", MIN_COL_INDEX, MIN_COL_INDEX + cols - 1);
		return false;
	}

	move_row -= MIN_ROW_INDEX;
	move_col -= MIN_COL_INDEX;

	// Validate the move
	if (move_act == REVEAL) {
		if (board[move_row][move_col] == CELL_FLAGGED) {
			printf("Invalid move! You cannot reveal a flagged cell!\n\n");
			return false;
		} else if (board[move_row][move_col] != CELL_HIDDEN) {
			printf("Invalid move! You cannot reveal a cell that is already revealed!\n\n");
			return false;
		}
	} else if (move_act == FLAG) {
		if (board[move_row][move_col] != CELL_HIDDEN && board[move_row][move_col] != CELL_FLAGGED) {
			printf("Invalid move! You cannot flag a revealed cell!\n\n");
			return false;
		}
	}

	return true;
}

/***********************************************************************************
 * DRAW_MINES: Draw the row and column, then verify whether the drawn cell         *
 *             already has a mine or is in the adjacent radius (the cells around   *
 *             the first move); in either case, draw the row and column again.     *
 *             If the drawn row and column pass the verification, assign true to   *
 *             is_mine[drawn_row][drawn_col] and decrement the mine counter.       *
 *             The loop ends when the counter reaches 0.                           *
 ***********************************************************************************/
void draw_mines(int rows, int cols, bool is_mine[rows][cols], int mine_counter, int first_move_row, int first_move_col) {
	while (mine_counter != 0) {
		// Draw the row and the column
		int drawn_row = rand() % rows;
		int drawn_col = rand() % cols;

		// If the cell already has a mine, draw again
		if (is_mine[drawn_row][drawn_col]) {
			continue;
		}

		// If the cell is in the adjacent radius of the first move, draw again
		if (first_move_row - ADJACENT_RADIUS <= drawn_row && drawn_row <= first_move_row + ADJACENT_RADIUS) {
			if (first_move_col - ADJACENT_RADIUS <= drawn_col && drawn_col <= first_move_col + ADJACENT_RADIUS) {
				continue;
			}
		}

		is_mine[drawn_row][drawn_col] = true;
		mine_counter--;
	}
}

/*****************************************************************************************
 * REVEAL_CELL: Reveal the move cell and the adjacent cells if adjacent_mine_counter()   *
 *              does not find any adjacent mine. Return 0 if the move is out of the      *
 *              bounds of the board or if the cell is already revealed or flagged.       *
 *              Return 1 and assign the number of adjacent mines to the board array if   *
 *              adjacent_mine_counter() finds at least one adjacent mine. If the move    *
 *              cell does not have any adjacent mine, assign CELL_REVEALED to the board  *
 *              array, call reveal_cell() recursively for each adjacent cell, and        *
 *              return the number of revealed cells.                                     *
 *****************************************************************************************/
int reveal_cell(int rows, int cols, char board[rows][cols], bool is_mine[rows][cols], int move_row, int move_col) {
	// Return 0 if move_row or move_col are negative or greater
	// than or equal to the number of rows or columns
	if (move_row < 0 || move_col < 0 || move_row >= rows || move_col >= cols) {
		return 0;
	}

	// Return 0 if the cell is not the CELL_HIDDEN character
	if (board[move_row][move_col] != CELL_HIDDEN) {
		return 0;
	}

	int mines = adjacent_mine_counter(rows, cols, is_mine, move_row, move_col);
	// Assign the number of adjacent mines and return 1 if the adjacent_mine_counter()
	// function finds at least one mine
	if (mines != 0) {
		board[move_row][move_col] = DIGIT_MIN + mines;
		return 1;
	}

	// Reveal the cell
	board[move_row][move_col] = CELL_REVEALED;

	// Count the number of revealed cells
	int reveal_counter = 1;

	// Call the reveal_cell() function recursively and increment the reveal_counter
	for (int i = move_row - ADJACENT_RADIUS; i <= move_row + ADJACENT_RADIUS; i++) {
		for (int j = move_col - ADJACENT_RADIUS; j <= move_col + ADJACENT_RADIUS; j++) {
			reveal_counter += reveal_cell(rows, cols, board, is_mine, i, j);
		}
	}

	return reveal_counter;
}

/**************************************************************************************
 * FLAG_CELL: Flag the move cell if it is not flagged or unflag it if it is already   *
 *            flagged. Return -1 if the cell was flagged or 1 if it was unflagged,    *
 *            which is the change in the number of remaining flags.                   *
 **************************************************************************************/
int flag_cell(int rows, int cols, char board[rows][cols], int move_row, int move_col) {
	// Flag or unflag the cell
	if (board[move_row][move_col] != CELL_FLAGGED) {
		board[move_row][move_col] = CELL_FLAGGED;
		return -1;
	} else {
		board[move_row][move_col] = CELL_HIDDEN;
		return 1;
	}
}

/***************************************************************************************
 * ADJACENT_MINE_COUNTER: Count the number of adjacent mines of the move. If i or j    *
 *                        are negative, greater than or equal to the number of rows or *
 *                        columns, or equal to the move row and column, continue to    *
 *                        the next iteration. After the loop, return mine_counter.     *
 ***************************************************************************************/
int adjacent_mine_counter(int rows, int cols, bool is_mine[rows][cols], int move_row, int move_col) {
	int mine_counter = 0;
	// Count the number of mines
	for (int i = move_row - ADJACENT_RADIUS; i <= move_row + ADJACENT_RADIUS; i++) {
		for (int j = move_col - ADJACENT_RADIUS; j <= move_col + ADJACENT_RADIUS; j++) {
			// Continue to the next iteration if i or j are negative or
			// greater than or equal to the number of rows or columns
			if (i < 0 || j < 0 || i >= rows || j >= cols) {
				continue;
			}

			// Continue to the next iteration if i and j are
			// equal to the move row and column
			if (i == move_row && j == move_col) {
				continue;
			}

			if (is_mine[i][j]) {
				mine_counter++;
			}
		}
	}
	return mine_counter;
}

/***************************************************************************************************
 * REVEAL_MINES: Reveal all the mines in the board array. If any cell is flagged and is a mine,    *
 *               do not change it, but if it is flagged and has no mine, assign CELL_WRONG_FLAG.   *
 *               If the move cell is a mine, assign CELL_TRIGGERED_MINE to the move cell.          *
 ***************************************************************************************************/
void reveal_mines(int rows, int cols, char board[rows][cols], bool is_mine[rows][cols], int move_row, int move_col) {
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			// Assign CELL_MINE to the cell if it has a mine
			if (is_mine[i][j]) {
				// If the cell contains a flag and is a mine, skip the rest of the iteration
				if (board[i][j] == CELL_FLAGGED) {
					continue;
				}

				board[i][j] = CELL_MINE;

			// Assign CELL_WRONG_FLAG if the flag is in one cell without mines
			} else if (board[i][j] == CELL_FLAGGED) {
				board[i][j] = CELL_WRONG_FLAG;
			}
		}
	}

	// If the move cell is a mine, assign CELL_TRIGGERED_MINE to the move cell
	if (is_mine[move_row][move_col]) {
		board[move_row][move_col] = CELL_TRIGGERED_MINE;
	}
}

/*******************************************************************************************
 * PRINT_SUMMARY: Print the victory or loss message, the number of performed revelations   *
 *                and the selected difficulty.                                             *
 *******************************************************************************************/
void print_summary(bool victory, int reveal_move_counter, int difficulty) {
	if (victory) {
		printf("You won!\n");
	} else {
		printf("You lost...\n");
	}

	printf("Performed revelations: %d\n", reveal_move_counter);
	printf("Difficulty: ");

	switch (difficulty) {
		case BEGINNER_DIFF:
			printf("beginner\n\n");
			break;
		case INTERMEDIARY_DIFF:
			printf("intermediary\n\n");
			break;
		case SPECIALIST_DIFF:
			printf("specialist\n\n");
			break;
	}
}

/*****************************************************************************************
 * READ_NUMBER: Read each digit of a number with char type and assemble an int number    *
 *              then return the number. If the input is invalid, return INVALID_INPUT.   *
 *****************************************************************************************/
int read_number(void) {
	char ch = getchar();

	ch = skip_spaces(ch);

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

	ch = skip_spaces(ch);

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

/*****************************************************************************
 * SKIP_SPACES: Skip blank spaces and return the first non-blank character.  *
 *****************************************************************************/
char skip_spaces(char ch) {
	while (ch == ' ') {
		ch = getchar();
	}

	return ch;
}

/********************************************************************************
 * CLEAN_BUFFER: Discard the remaining input including the newline character.   *
 ********************************************************************************/
void clean_buffer(void) {
	while (getchar() != '\n') {
		;
	}
}
