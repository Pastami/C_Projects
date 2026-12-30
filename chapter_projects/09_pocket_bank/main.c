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

void print_menu(char account);

char read_option(char min_option, char max_option, bool is_option);

void clear_buffer(void);

char choose_account(void);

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
void print_menu(char account) {
	printf("Current account: %c\n\n", account);

	printf("%c - Withdraw\n", MENU_WITHDRAW);
	printf("%c - Deposit\n", MENU_DEPOSIT);
	printf("%c - Transfer\n", MENU_TRANSFER);
	printf("%c - View history\n", MENU_HISTORY);
	printf("%c - Check balance\n", MENU_BALANCE);
	printf("%c - Switch account\n", MENU_SWITCH);
	printf("%c - Exit\n\n", MENU_EXIT);
}

/*****************************************************************************************************
 * read_option: Prompt the user for an option or an account, then return a single character          *
 *              (converted to uppercase if it is a letter). If the input is empty, out of range      *
 *              or has too many characters, print an error message and ask the user for a new input. *                                             *
 *****************************************************************************************************/
char read_option(char min_option, char max_option, bool is_option) {
	// Ask for an input until it is valid
	char ch;
	for (;;) {
		if (is_option) {
			printf("Enter an option: ");
		} else {
			printf("Enter an account: ");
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

/*****************************************************************
 * clear_buffer: Consume the remaining characters in the buffer. *
 *****************************************************************/
void clear_buffer(void) {
	while (getchar() != '\n') {
		;
	}
}

/**
 * choose_account: Return the chosen account.
 **/
char choose_account(void) {
	return read_option(ACCOUNT_MIN, ACCOUNT_MAX, false);
}
