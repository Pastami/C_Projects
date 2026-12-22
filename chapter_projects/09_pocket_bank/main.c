#include <stdio.h>

void print_menu(char account);

void clear_buffer(void);

int main(void) {
	printf("=====================\n");
	printf("     POCKET BANK     \n");
	printf("=====================\n\n");

	char account = 'A';
	print_menu(account);

	return 0;
}

/************************************************************************
 * print_menu: Print the menu with the current account and the options. *
 ************************************************************************/
void print_menu(char account) {
	printf("Current account: %c\n\n", account);

	printf("1 - Withdraw\n");
	printf("2 - Deposit\n");
	printf("3 - Transfer\n");
	printf("4 - View history\n");
	printf("5 - Check balance\n");
	printf("6 - Switch account\n");
	printf("7 - Exit\n\n");
}

/*****************************************************************
 * clear_buffer: Consume the remaining characters in the buffer. *
 *****************************************************************/
void clear_buffer(void) {
	while (getchar() != '\n') {
		;
	}
}
