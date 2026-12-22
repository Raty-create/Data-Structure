#include <stdio.h>
#include <windows.h>

#define ROW 19
#define COL 19

void printBoard(char board[ROW][COL]) {
	for (int i = 0; i < ROW; i++) {
		for (int j = 0; j < COL; j++) {
			printf("%c ", board[i][j]);
		}
		printf("\n");
	}
}

int main() {
	char board[ROW][COL];
	int inputX;
	int inputY;
	int turn = 0;
	int CountBlack = 0;
	int CountWhite = 0;

	for (int i = 0; i < ROW; i++) {
		for (int j = 0; j < COL; j++) {
			board[i][j] = '+';
		}
	}

	while (1) {
		system("cls");

		printBoard(board);

		printf("놓인 검은 돌의 개수: %d, 놓인 흰 돌의 개수: %d\n", CountBlack, CountWhite);

		if (turn % 2 == 0) {
			printf("검은 돌을 놓을 좌표(x y)를 입력하세요: ");
		}
		else {
			printf("흰 돌을 놓을 좌표(x y)를 입력하세요: ");
		}

		while (scanf_s(" %d %d", &inputX, &inputY) != 2) {
			printf("숫자를 입력해주세요\n");

			while (getchar() != '\n');

			if (turn % 2 == 0) {
				printf("검은 돌을 놓을 좌표(x y)를 입력하세요: ");
			}
			else {
				printf("흰 돌을 놓을 좌표(x y)를 입력하세요: ");
			}
		}
		while (getchar() != '\n');

		if (inputX < 0 || inputX >= COL || inputY < 0 || inputY >= ROW) {
			printf("범위를 벗어난 좌표입니다.");
			Sleep(3000);
		}
		else if (board[inputY][inputX] == '@' || board[inputY][inputX] == 'o') {
			printf("이미 돌이 놓여 있습니다.");
			Sleep(3000);
		}
		else if (turn % 2 == 0) {
			board[inputY][inputX] = '@';
			turn++;
			CountBlack++;
		}
		else {
			board[inputY][inputX] = 'o';
			turn++;
			CountWhite++;
		}

		if (CountBlack + CountWhite == ROW * COL) {
			system("cls");

			printBoard(board);

			printf("놓인 검은 돌의 개수: %d, 놓인 흰 돌의 개수: %d\n", CountBlack, CountWhite);
			printf("게임 끝!");
			break;
		}
	}
	return 0;
}