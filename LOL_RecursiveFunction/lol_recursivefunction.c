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

int Search_R(LOL champ[], int pos, int n, const char* name) {
	if (n == 0)
		return -1;
	else if (champ[pos].name[0] != '\0' && strcmp(champ[pos].name, name) == 0)
		return pos;
	else
		return Search_R(champ, pos + 1, n - 1, name);
}

int Insert_R(LOL champ[], int pos, int n) {
	if (n == 0)
		return -1;
	else if (champ[pos].name[0] == '\0')
		return pos;
	else
		return Insert_R(champ, pos + 1, n - 1);
}

int Delete_R(LOL champ[], int pos, int n, const char* name) {
	if (n == 0)
		return -1;
	else if (champ[pos].name[0] != '\0' && strcmp(champ[pos].name, name) == 0) {
		champ[pos].name[0] = champ[pos].position[0] = '\0';
		champ[pos].hp = champ[pos].mp = champ[pos].speed = champ[pos].range = 0;
		return 0;
	}
	else
		return Delete_R(champ, pos + 1, n - 1, name);
}

int DeleteAll_R(LOL champ[], int pos, int n, const char* delPos) {
	if (n == 0)
		return 0;

	int deleted = 0;
	if (champ[pos].name[0] != '\0' && strcmp(champ[pos].position, delPos) == 0) {
		champ[pos].name[0] = champ[pos].position[0] = '\0';
		champ[pos].hp = champ[pos].mp = champ[pos].speed = champ[pos].range = 0;
		deleted = 1;
	}

	return deleted + DeleteAll_R(champ, pos + 1, n - 1, delPos);
}

int PrintAll_R(LOL champ[], int pos, int n) {
	if (n == 0)
		return 0;

	if (champ[pos].name[0] != '\0') {
		printf("%s\t%d\t%d\t%d\t%d\t%s\n", champ[pos].name, champ[pos].hp, champ[pos].mp, champ[pos].speed, champ[pos].range, champ[pos].position);
	}

	return PrintAll_R(champ, pos + 1, n - 1);
}

int FindMaxHp_R(LOL champ[], int pos, int n, int maxHp) {
	if (n == 0)
		return maxHp;

	if (champ[pos].name[0] != '\0') {
		if (champ[pos].hp > maxHp) {
			maxHp = champ[pos].hp;
		}
	}

	return FindMaxHp_R(champ, pos + 1, n - 1, maxHp);
}

void SortByHp_R(LOL champ[], int pos, int n) {
	if (n <= 1)
		return;

	if (pos < n - 1) {
		if (champ[pos].hp < champ[pos + 1].hp) {
			LOL temp = champ[pos];
			champ[pos] = champ[pos + 1];
			champ[pos + 1] = temp;
		}
		SortByHp_R(champ, pos + 1, n);
	}
	else {
		SortByHp_R(champ, 0, n - 1);
	}
}

int main() {
	LOL champ[SIZE];
	int champCount = 0;
	char line[SIZE];

	FILE* fp = fopen("testdata.txt", "r");

	if (fp == NULL) {
		printf("파일 열기 실패");
		return 0;
	}

	while (fgets(line, sizeof(line), fp) != NULL) {
		if (sscanf(line, "%49[^\t]\t%d\t%d\t%d\t%d\t%s", champ[champCount].name, &champ[champCount].hp, &champ[champCount].mp, &champ[champCount].speed, &champ[champCount].range, champ[champCount].position) == 6) {
			if (strcmp(champ[champCount].name, "-") == 0) {
				champ[champCount].name[0] = '\0';
			}
			champCount++;
		}
	}

	fclose(fp);

	while (1) {
		system("cls");

		int num;

		printf("1. Search\n");
		printf("2. Insert\n");
		printf("3. Delete\n");
		printf("4. DeleteAll\n");
		printf("5. PrintAll\n");
		printf("6. FindMaxHp\n");
		printf("7. SortByHp\n");
		printf("0. Exit\n");
		printf("원하시는 옵션의 숫자를 입력해주세요: ");
		if (scanf(" %d", &num) != 1) {
			printf("숫자를 입력해주세요.");
			Sleep(3000);
			while (getchar() != '\n');
			break;
		}
		if (num == 0) {
			printf("\n프로그램 종료\n");
			return 0;
		}
		if (num < 0 || num > 7) {
			printf("없는 옵션입니다.(0~7)");
			Sleep(3000);
			while (getchar() != '\n');
			break;
		}

		switch (num) {
		case 1: {
			char champName[50];

			printf("정보가 궁금한 챔피언의 닉네임을 입력해주세요: ");
			scanf(" %49[^\n]", champName);

			int printChamp = Search_R(champ, 0, champCount, champName);

			if (printChamp != -1) {
				printf("\nname: %s\n", champ[printChamp].name);
				printf("hp: %d\n", champ[printChamp].hp);
				printf("mp: %d\n", champ[printChamp].mp);
				printf("speed: %d\n", champ[printChamp].speed);
				printf("range: %d\n", champ[printChamp].range);
				printf("position: %s\n\n", champ[printChamp].position);

				system("pause");
			}
			else {
				printf("존재하지 않는 챔피언입니다.");
				Sleep(3000);
				while (getchar() != '\n');
				break;
			}

			break;
		}
		case 2: {
			LOL newChamp;
			int found = 0;

			printf("추가할 챔피언의 정보 입력\n");

			printf("name: ");
			scanf(" %49[^\n]", newChamp.name);
			for (int i = 0; i < champCount; i++) {
				if (strcmp(champ[i].name, newChamp.name) == 0) {
					found = 1;

					printf("사용할 수 없는 닉네임입니다.");
					Sleep(3000);
					while (getchar() != '\n');
					break;
				}
			}
			if (found == 1) {
				break;
			}

			printf("hp: ");
			if (scanf(" %d", &newChamp.hp) != 1 || newChamp.hp <= 0) {
				printf("0보다 큰 숫자를 입력해주세요.");
				Sleep(3000);
				while (getchar() != '\n');
				break;
			}

			printf("mp: ");
			if (scanf(" %d", &newChamp.mp) != 1 || newChamp.mp <= 0) {
				printf("0보다 큰 숫자를 입력해주세요.");
				Sleep(3000);
				while (getchar() != '\n');
				break;
			}

			printf("speed: ");
			if (scanf(" %d", &newChamp.speed) != 1 || newChamp.speed <= 0) {
				printf("0보다 큰 숫자를 입력해주세요.");
				Sleep(3000);
				while (getchar() != '\n');
				break;
			}

			printf("range: ");
			if (scanf(" %d", &newChamp.range) != 1 || newChamp.range <= 0) {
				printf("0보다 큰 숫자를 입력해주세요.");
				Sleep(3000);
				while (getchar() != '\n');
				break;
			}

			printf("position: ");
			scanf(" %19[^\n]", newChamp.position);
			if (strcmp(newChamp.position, "top") != 0 &&
				strcmp(newChamp.position, "jungle") != 0 &&
				strcmp(newChamp.position, "mid") != 0 &&
				strcmp(newChamp.position, "bottom") != 0 &&
				strcmp(newChamp.position, "support") != 0) {
				printf("해당 포지션은 없는 포지션입니다.(top, jungle, mid, bottom, support)");
				Sleep(3000);
				while (getchar() != '\n');
				break;
			}

			int indexNULL = Insert_R(champ, 0, champCount);

			if (indexNULL != -1) {
				champ[indexNULL] = newChamp;
			}
			else {
				if (champCount < SIZE) {
					champ[champCount] = newChamp;
					champCount++;
				}
				else {
					printf("더 이상 추가할 수 없습니다.");
					Sleep(3000);
					while (getchar() != '\n');
					break;
				}
			}

			FILE* fp2 = fopen("testdata.txt", "w");

			if (fp2 == NULL) {
				printf("파일 열기 실패");
				Sleep(3000);
				break;
			}

			for (int i = 0; i < champCount; i++) {
				if (champ[i].name[0] == '\0') {
					fprintf(fp2, "-\t0\t0\t0\t0\t-\n");
				}
				else {
					fprintf(fp2, "%s\t%d\t%d\t%d\t%d\t%s\n", champ[i].name, champ[i].hp, champ[i].mp, champ[i].speed, champ[i].range, champ[i].position);
				}
			}

			fclose(fp2);

			printf("추가 완료!");
			Sleep(3000);

			break;
		}
		case 3: {
			char NameDelChamp[50];

			for (int i = 0; i < champCount; i++) {
				if (champ[i].name[0] != '\0') {
					printf("%s\t%d\t%d\t%d\t%d\t%s\n", champ[i].name, champ[i].hp, champ[i].mp, champ[i].speed, champ[i].range, champ[i].position);
				}
			}

			printf("삭제할 챔피언의 닉네임을 입력해주세요: ");
			scanf(" %49[^\n]", NameDelChamp);

			int DelChamp = Delete_R(champ, 0, champCount, NameDelChamp);

			if (DelChamp != -1) {
				printf("삭제 완료!");
				Sleep(3000);
			}
			else {
				printf("존재하지 않는 챔피언입니다.");
				Sleep(3000);
				while (getchar() != '\n');
				break;
			}

			FILE* fp3 = fopen("testdata.txt", "w");

			if (fp3 == NULL) {
				printf("파일 열기 실패");
				Sleep(3000);
				break;
			}

			for (int i = 0; i < champCount; i++) {
				if (champ[i].name[0] == '\0') {
					fprintf(fp3, "-\t0\t0\t0\t0\t-\n");
				}
				else {
					fprintf(fp3, "%s\t%d\t%d\t%d\t%d\t%s\n", champ[i].name, champ[i].hp, champ[i].mp, champ[i].speed, champ[i].range, champ[i].position);
				}
			}

			fclose(fp3);

			break;
		}
		case 4: {
			char PosDelChamp[50];

			for (int i = 0; i < champCount; i++) {
				if (champ[i].name[0] != '\0') {
					printf("%s\t%d\t%d\t%d\t%d\t%s\n", champ[i].name, champ[i].hp, champ[i].mp, champ[i].speed, champ[i].range, champ[i].position);
				}
			}

			printf("삭제할 포지션을 입력해주세요: ");
			scanf(" %49[^\n]", PosDelChamp);

			int deletedCount = DeleteAll_R(champ, 0, champCount, PosDelChamp);

			if (deletedCount != 0) {
				printf("해당 포지션인 챔피언 모두 삭제 완료!");
				Sleep(3000);
			}
			else {
				printf("존재하지 않는 포지션입니다.");
				Sleep(3000);
				while (getchar() != '\n');
				break;
			}

			FILE* fp4 = fopen("testdata.txt", "w");

			if (fp4 == NULL) {
				printf("파일 열기 실패");
				Sleep(3000);
				break;
			}

			for (int i = 0; i < champCount; i++) {
				if (champ[i].name[0] == '\0') {
					fprintf(fp4, "-\t0\t0\t0\t0\t-\n");
				}
				else {
					fprintf(fp4, "%s\t%d\t%d\t%d\t%d\t%s\n", champ[i].name, champ[i].hp, champ[i].mp, champ[i].speed, champ[i].range, champ[i].position);
				}
			}

			fclose(fp4);

			break;
		}
		case 5: {
			PrintAll_R(champ, 0, champCount);

			system("pause");

			break;
		}
		case 6: {
			int firstHpIdx;
			int maxHpIdx;
			int found = 0;

			for (int i = 0; i < champCount; i++) {
				if (champ[i].name[0] != '\0') {
					firstHpIdx = champ[i].hp;
					maxHpIdx = FindMaxHp_R(champ, i + 1, champCount, firstHpIdx);
					found = 1;
					break;
				}
			}

			if (!found) {
				printf("데이터가 없습니다.");
				Sleep(3000);
				break;
			}

			for (int j = 0; j < champCount; j++) {
				if (champ[j].name[0] != '\0' && champ[j].hp == maxHpIdx) {
					printf("가장 체력이 큰 챔피언의 정보\n");
					printf("name: %s\n", champ[j].name);
					printf("hp: %d\n", champ[j].hp);
					printf("mp: %d\n", champ[j].mp);
					printf("speed: %d\n", champ[j].speed);
					printf("range: %d\n", champ[j].range);
					printf("position: %s\n\n", champ[j].position);
				}
			}

			system("pause");

			break;
		}
		case 7: {
			LOL original[SIZE];

			memcpy(original, champ, sizeof(LOL)* champCount);

			SortByHp_R(original, 0, champCount);

			for (int i = 0; i < champCount; i++) {
				if (original[i].name[0] != '\0') {
					printf("%s\t%d\t%d\t%d\t%d\t%s\n", original[i].name, original[i].hp, original[i].mp, original[i].speed, original[i].range, original[i].position);
				}
			}

			system("pause");

			break;
		}
		}
	}

	return 0;
}