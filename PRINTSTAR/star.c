/*#include <stdio.h>
#include <time.h>

void printAStar() {
	printf("*");
}

void printStars(int a) {
	for (int j = 0; j <= a; j++) {
		printf("*");
		Sleep(100);
	}
	printf("\n");
}

void restar(int c) {
	if (c == 0) return 0;

	restar(c - 1);  // restar(3) -> c = 3, restar(2) -> c = 2, restar(1) -> c = 1, restar(0) -> c = 0
					// 재귀함수는 끝나면 순서대로 저장했던 걸 역으로 출력
	for (int i = 0; i < c; i++) {
		printf("*");
		Sleep(100);
	}
	printf("\n");
}

int main() {
	int cmd;

	printf("줄 수: ");
	scanf_s("%d", &cmd);

	restar(cmd);
}*/

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>
#include <string.h>

#define SIZE 100

typedef struct {
	char name[50];
	int hp;
	int mp;
	int speed;
	int range;
	char position[20];
} LOL;

int main() {
	LOL champ[SIZE];
	int count = 0;
	char line[200];

	FILE* fp = fopen("testdata.txt", "r");

	if (fp == NULL) {
		printf("파일 열기 실패\n");
		return 0;
	}

	while (fgets(line, sizeof(line), fp) != NULL) {
	if (sscanf(line, "%[^\t]\t%d\t%d\t%d\t%d\t%s", champ[count].name, &champ[count].hp, &champ[count].mp, &champ[count].speed, &champ[count].range, champ[count].position) == 6) {
			count++;
		}
	}
	
	fclose(fp);

	while (1) {
		system("cls");

		int num;

		printf("1. Search\n");
		printf("2. Insert\n");
		printf("3. Delete\n");
		printf("4. Deleteall\n");
		printf("5. PrintAll\n");
		printf("6. FindMaxHP\n");
		printf("7. SortByHp\n");
		printf("0. Exit\n");
		printf("원하시는 옵션의 숫자를 입력해주세요: ");
		if ((scanf(" %d", &num)) != 1) {
			printf("숫자를 입력하세요.\n");
			Sleep(2000);
			while (getchar() != '\n');
			continue;
		}

		if (num == 0) {
			printf("프로그램 종료\n");
			break;
		}
		if (num < 1 || num > 7) {
			printf("존재하지 않는 옵션입니다.");
			Sleep(3000);
			continue;
		}

		switch (num) {
		case 1: {
			char name[50];
			int found = 0;

			printf("챔피언 이름을 입력하세요: ");
			scanf(" %[^\n]", name);

			for (int i = 0; i < count; i++) {
				if (strcmp(name, champ[i].name) == 0) {
					found = 1;
					printf("챔피언: %s\n", champ[i].name);
					printf("hp: %d\n", champ[i].hp);
					printf("mp: %d\n", champ[i].mp);
					printf("speed: %d\n", champ[i].speed);
					printf("range: %d\n", champ[i].range);
					printf("position: %s\n", champ[i].position);

					system("pause");
				}
			}

			if (!found) {
				printf("해당 챔피언을 찾을 수 없습니다.\n");
				Sleep(3000);
			}
			break;
		}

		case 2: {
			LOL newchamp;

			printf("추가할 챔피언의 정보 입력(이름, hp, mp, speed, range, position)\n");
			printf("이름: ");
			scanf(" %[^\n]", newchamp.name);

			printf("hp: ");
			if ((scanf(" %d", &newchamp.hp) != 1)) {
				printf("숫자를 입력하세요.");
				Sleep(2000);
				while (getchar() != '\n');
				continue;
			}

			printf("mp: ");
			if ((scanf(" %d", &newchamp.mp) != 1)) {
				printf("숫자를 입력하세요.");
				Sleep(2000);
				while (getchar() != '\n');
				continue;
			}

			printf("speed: ");
			if ((scanf(" %d", &newchamp.speed) != 1)) {
				printf("숫자를 입력하세요.");
				Sleep(2000);
				while (getchar() != '\n');
				continue;
			}

			printf("range: ");
			if ((scanf(" %d", &newchamp.range) != 1)) {
				printf("숫자를 입력하세요.");
				Sleep(2000);
				while (getchar() != '\n');
				continue;
			}

			printf("position: ");
			scanf(" %s", newchamp.position);

			if (strcmp(newchamp.position, "top") != 0 &&
				strcmp(newchamp.position, "jungle") != 0 &&
				strcmp(newchamp.position, "mid") != 0 &&
				strcmp(newchamp.position, "bottom") != 0 &&
				strcmp(newchamp.position, "support") != 0) {
				printf("입력하신 포지션은 잘못된 포지션입니다.\n");
				Sleep(3000);
				break;
			}

			champ[count] = newchamp;

			if (count >= SIZE) {
				printf("더 이상 추가할 수 없습니다.\n");
				Sleep(3000);
				break;
			}
			else {
				count++;
			}


			FILE* fp = fopen("testdata.txt", "a");

			fprintf(fp, "\n%s\t%d\t%d\t%d\t%d\t%s", newchamp.name, newchamp.hp, newchamp.mp, newchamp.speed, newchamp.range, newchamp.position);

			fclose(fp);

			printf("추가 완료!\n");
			Sleep(3000);

			break;
		}

		case 3: {
			char DeleteChampName[50];
			int found = 0;

			printf("삭제할 챔피언의 이름을 입력하세요: ");
			scanf(" %[^\n]", DeleteChampName);

			for (int i = 0; i < count; i++) {
				if (strcmp(DeleteChampName, champ[i].name) == 0) {
					found = 1;

					for (int j = i; j < count - 1; j++) {
						champ[j] = champ[j + 1];
					}
					count--;
					break;
				}
			}

			if (!found) {
				printf("해당 챔피언을 찾을 수 없습니다.\n");
				Sleep(3000);
			}
			else {
				FILE* fp = fopen("testdata.txt", "w");

				for (int i = 0; i < count; i++) {
					if (i == count - 1) {
						fprintf(fp, "%s\t%d\t%d\t%d\t%d\t%s", champ[i].name, champ[i].hp, champ[i].mp, champ[i].speed, champ[i].range, champ[i].position);
					}
					else {
						fprintf(fp, "%s\t%d\t%d\t%d\t%d\t%s\n", champ[i].name, champ[i].hp, champ[i].mp, champ[i].speed, champ[i].range, champ[i].position);
					}
				}

				fclose(fp);

				printf("삭제 완료!");
				Sleep(3000);
				break;
			}
			break;
		}

		case 4: {
			char DeleteChampPosition[20];
			int found = 0;

			printf("삭제할 Position을 입력하세요: ");
			scanf(" %s", DeleteChampPosition);

			for (int i = 0; i < count; i++) {
				if (strcmp(DeleteChampPosition, champ[i].position) == 0) {
					found = 1;

					for (int j = i; j < count - 1; j++) {
						champ[j] = champ[j + 1];
					}
					count--;
					i--;
				}
			}

			if (!found) {
				printf("해당 position은 찾을 수 없습니다.");
				Sleep(3000);
			}
			else {
				FILE* fp = fopen("testdata.txt", "w");

				for (int i = 0; i < count; i++) {
					if (i == count - 1) {
						fprintf(fp, "%s\t%d\t%d\t%d\t%d\t%s", champ[i].name, champ[i].hp, champ[i].mp, champ[i].speed, champ[i].range, champ[i].position);
					}
					else {
						fprintf(fp, "%s\t%d\t%d\t%d\t%d\t%s\n", champ[i].name, champ[i].hp, champ[i].mp, champ[i].speed, champ[i].range, champ[i].position);
					}
				}

				fclose(fp);

				printf("모두 삭제 완료!");
				Sleep(3000);
				break;
			}
			break;
		}

		case 5: {
			for (int i = 0; i < count; i++) {
				printf("%s\t%d\t%d\t%d\t%d\t%s\n", champ[i].name, champ[i].hp, champ[i].mp, champ[i].speed, champ[i].range, champ[i].position);
			}
			system("pause");
			break;
		}

		case 6: {
			int MaxHp = 0;

			for (int i = 1; i < count; i++) {
				if (champ[i].hp > champ[MaxHp].hp) {
					MaxHp = i;
				}
			}

			printf("가장 체력이 큰 챔피언\n");
			printf("챔피언: %s\n", champ[MaxHp].name);
			printf("hp: %d\n", champ[MaxHp].hp);
			printf("mp: %d\n", champ[MaxHp].mp);
			printf("speed: %d\n", champ[MaxHp].speed);
			printf("range: %d\n", champ[MaxHp].range);
			printf("position: %s\n", champ[MaxHp].position);

			break;
		}

		case 7: {
			for (int i = 0; i < count - 1; i++) {
				for (int j = 0; j < count - i - 1; j++) {
					if (champ[j].hp < champ[j + 1].hp) {
						LOL temp = champ[j];
						champ[j] = champ[j + 1];
						champ[j + 1] = temp;
					}
				}
			}

			FILE* fp = fopen("testdata.txt", "w");

			if (fp == NULL) {
				printf("파일 열기 실패");
				return 0;
			}

			for (int k = 0; k < count; k++) {
				if (k == count - 1) {
					fprintf(fp, "%s\t%d\t%d\t%d\t%d\t%s", champ[k].name, champ[k].hp, champ[k].mp, champ[k].speed, champ[k].range, champ[k].position);
				}
				else {
					fprintf(fp, "%s\t%d\t%d\t%d\t%d\t%s\n", champ[k].name, champ[k].hp, champ[k].mp, champ[k].speed, champ[k].range, champ[k].position);
				}
			}

			fclose(fp);

			printf("체력이 큰 챔피언부터 파일에 저장 완료!");
			Sleep(3000);
			break;
		}

		}
	}
	return 0;
}