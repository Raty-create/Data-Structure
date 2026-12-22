#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>

#define OBJ1 'C'
#define OBJ2 'c'
#define BREADTH 20

int main() {
	int j = 0;
	char input;
	char arr[BREADTH + 1];

	arr[0] = OBJ1;
	for (int i = 1; i < BREADTH; i++) {
		arr[i] = ',';
	}

	arr[BREADTH] = '\0';

	while (1) {
		system("cls");

		printf("%s\n", arr);
		printf("Move Right(->) | Quit(q): ");

		input = _getch();

		if (input == 'q')
			break;

		if (input == 224 || input == 0 || input == -32) {

			int key = _getch();

			if (key == 77 && j < BREADTH - 1) {
				arr[j] = ',';
				j++;

				if ((j % 2) == 0)
					arr[j] = OBJ1;
				else
					arr[j] = OBJ2;
			}
			if (key == 75 && j > 0) {
				arr[j] = ',';
				j--;

				if ((j % 2) == 0)
					arr[j] = OBJ1;
				else
					arr[j] = OBJ2;
			}
		}
	}
	return 0;
}