#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>

#define MENU_WITHDRAW '1'
#define MENU_DEPOSIT '2'
#define MENU_TRANSFER '3'
#define MENU_HISTORY '4'
#define MENU_BALANCE '5'
#define MENU_SWITCH '6'
#define MENU_EXIT '7'

#define ACCOUNT_COUNT 5
#define ACCOUNT_MIN 'A'
#define ACCOUNT_MAX (ACCOUNT_MIN + ACCOUNT_COUNT - 1)

#define DIGIT_MIN '0'
#define DIGITS_LEN 10
#define GROUP_LEN 3

long balance[ACCOUNT_COUNT] = {150050, 25000, 0, 100000000, 5};

void print_menu(const char account);

void print_balance(const char account);
char choose_account(void);

char read_option(const char min_option, const char max_option, const bool is_option);
void print_amount(const long amount);
void clear_buffer(void);

int main(void) {
	printf("=====================\n");
	printf("     POCKET BANK     \n");
	printf("=====================\n\n");

	char account = choose_account();
	for (;;) {
		print_menu(account);
		char option = read_option(MENU_WITHDRAW, MENU_EXIT, true);
		switch (option) {
			case MENU_WITHDRAW:
				break;
			case MENU_DEPOSIT:
				break;
			case MENU_TRANSFER:
				break;
			case MENU_HISTORY:
				break;
			case MENU_BALANCE:
				print_balance(account);
				break;
			case MENU_SWITCH:
				account = choose_account();
				break;
			case MENU_EXIT:
				return 0;
		}
	}
}

/************************************************************************
 * print_menu: Print the menu with the current account and the options. *
 ************************************************************************/
void print_menu(const char account) {
	printf("Current account: %c\n\n", account);

	printf("%c - Withdraw\n", MENU_WITHDRAW);
	printf("%c - Deposit\n", MENU_DEPOSIT);
	printf("%c - Transfer\n", MENU_TRANSFER);
	printf("%c - View history\n", MENU_HISTORY);
	printf("%c - Check balance\n", MENU_BALANCE);
	printf("%c - Switch account\n", MENU_SWITCH);
	printf("%c - Exit\n\n", MENU_EXIT);
}

/**********************************************
 * choose_account: Return the chosen account. *
 **********************************************/
char choose_account(void) {
	return read_option(ACCOUNT_MIN, ACCOUNT_MAX, false);
}

/************************************************************
 * print_balance: Print the balance of the current account. *
 ************************************************************/
void print_balance(const char account) {
	printf("The current balance of %c is $", account);
	print_amount(balance[account - ACCOUNT_MIN]);
	printf("\n\n");
}

/*****************************************************************************************************
 * read_option: Prompt the user for an option or an account, then return a single character          *
 *              (converted to uppercase if it is a letter). If the input is empty, out of range      *
 *              or has too many characters, print an error message and ask the user for a new input. *                                             *
 *****************************************************************************************************/
char read_option(const char min_option, const char max_option, const bool is_option) {
	// Ask for an input until it is valid
	char ch;
	for (;;) {
		if (is_option) {
			printf("Enter an option (%c-%c): ", min_option, max_option);
		} else {
			printf("Enter an account (%c-%c): ", min_option, max_option);
		}
		ch = toupper((unsigned char) getchar());

		// Verify whether the input is empty or not
		if (ch == '\n') {
			printf("Empty option! Enter a character between %c and %c!\n", min_option, max_option);
			continue;
		}

		// Verify whether the input is out of range or not
		if (ch < min_option || ch > max_option) {
			printf("Invalid option! Enter a character between %c and %c!\n", min_option, max_option);
			clear_buffer();
			continue;
		}

		// Verify whether the input has more than one character or not
		if (getchar() != '\n') {
			printf("Too many characters! Enter a character between %c and %c!\n", min_option, max_option);
			clear_buffer();
			continue;
		}

		break;
	}

	putchar('\n');
	return ch;
}

/**********************************************************************************
 * print_amount: Print the amount, given in cents, as dollars with separators and *
 *               two-digit cents.                                                 *
 **********************************************************************************/
void print_amount(const long amount) {
	// Calculate the dollars
	long dollars = amount / 100;

	char digits[DIGITS_LEN];
	int digit_counter = 0;
	int group_digits = 0;
	do {
		// Split the dollars into digits and count the number of digits
		digits[digit_counter] = (dollars % 10) + DIGIT_MIN;
		digit_counter++;

		// Remove the digit that was separated
		dollars /= 10;

		// Count the digits in the current group
		group_digits++;
		// Put a separator between the groups of digits and reset the counter
		if (group_digits == GROUP_LEN && dollars != 0) {
			digits[digit_counter] = ',';
			digit_counter++;
			group_digits = 0;
		}
	} while (dollars != 0);

	// Print the dollars with the separators
	for (int i = digit_counter - 1; i >= 0; i--) {
		putchar(digits[i]);
	}
	putchar('.');

	// Calculate and print the cents
	int cents = amount % 100;
	printf("%.2d", cents);
}

/*****************************************************************
 * clear_buffer: Consume the remaining characters in the buffer. *
 *****************************************************************/
void clear_buffer(void) {
	while (getchar() != '\n') {
		;
	}
}
