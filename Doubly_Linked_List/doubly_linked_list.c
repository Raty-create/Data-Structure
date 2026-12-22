#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <string.h>

#define SIZE 100
#define NAMELIMIT 52
#define POSLIMIT 22
#define COUNT(arr) (sizeof(arr) / sizeof(arr[0]))

typedef struct {
	char name[NAMELIMIT];
	int hp;
	int mp;
	int speed;
	int range;
	char position[POSLIMIT];
} LOL;

typedef LOL element;

typedef struct ListNode {
	element data;
	struct ListNode* linkFront;
	struct ListNode* linkBack;
} ListNode;

typedef struct {
	ListNode* head;
	ListNode* tail;
} List;

List Array2SLinkedList(LOL* arr, int length) {
	List list = { NULL,NULL };

	if (length == 0) return list;

	ListNode* node = (ListNode*)malloc(sizeof(ListNode));
	node->data = arr[0];

	list.head = list.tail = node;
	node->linkFront = node;
	node->linkBack = node;

	for (int i = 1; i < length; i++) {
		node = (ListNode*)malloc(sizeof(ListNode));
		node->data = arr[i];

		list.tail->linkBack = node;
		node->linkFront = list.tail;
		list.tail = node;

		list.tail->linkBack = list.head;
		list.head->linkFront = list.tail;
	}

	return list;
}

void PrintNode(ListNode* node) {
	if (node == NULL) return;

	printf("Name: %s\n", node->data.name);
	printf("Hp: %d\n", node->data.hp);
	printf("Mp: %d\n", node->data.mp);
	printf("Speed: %d\n", node->data.speed);
	printf("Range: %d\n", node->data.range);
	printf("Position: %s\n", node->data.position);
}

void FilePrint(FILE* fp, List list) {
	if (list.head != NULL) {
		ListNode* save = list.head;

		do {
			fprintf(fp, "%s\t%d\t%d\t%d\t%d\t%s\n", save->data.name, save->data.hp, save->data.mp, save->data.speed, save->data.range, save->data.position);
			save = save->linkBack;
		} while (save != list.head);
	}
}

void FreeAll_SL(List list) {
	if (list.head == NULL) return;

	ListNode* curr, * start, * next;
	curr = start = list.head;

	do {
		next = curr->linkBack;
		free(curr);
		curr = next;
	} while (curr != list.head);
}

ListNode* SearchName_SL(List list, const char* name) {
	if (list.head == NULL) return NULL;

	ListNode* curr = list.head;

	do {
		if (strcmp(curr->data.name, name) == 0)
			return curr;
		else
			curr = curr->linkBack;
	} while (curr != list.head);

	return NULL;
}

ListNode* SearchPos_SL(List list, const char* position) {
	if (list.head == NULL) return NULL;

	ListNode* curr = list.head;

	do {
		if (strcmp(curr->data.position, position) == 0)
			return curr;
		else
			curr = curr->linkBack;
	} while (curr != list.head);

	return NULL;
}

List Insert_SL(List list, LOL value) {
	ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));
	newNode->data = value;

	if (list.head == NULL) {
		list.head = list.tail = newNode;
		newNode->linkFront = newNode;
		newNode->linkBack = newNode;

		return list;
	}

	if (newNode->data.hp >= list.head->data.hp) {
		newNode->linkBack = list.head;
		list.head->linkFront = newNode;
		list.head = newNode;

		newNode->linkFront = list.tail;
		list.tail->linkBack = newNode;

		return list;
	}

	if (newNode->data.hp <= list.tail->data.hp) {
		list.tail->linkBack = newNode;
		newNode->linkFront = list.tail;
		list.tail = newNode;

		newNode->linkBack = list.head;
		list.head->linkFront = newNode;

		return list;
	}

	ListNode* curr = list.head;
	ListNode* prev = list.tail;;
	do {
		if (prev->data.hp >= newNode->data.hp && curr->data.hp <= newNode->data.hp) {
			prev->linkBack = newNode;
			newNode->linkFront = prev;

			newNode->linkBack = curr;
			curr->linkFront = newNode;

			return list;
		}
		else {
			prev = curr;
			curr = curr->linkBack;
		}
	} while (curr != list.head);

	return list;
}

List Delete_SL(List list, const char* name) {
	if (list.head == NULL) return list;

	ListNode* curr, * prev, * next;
	curr = list.head;
	prev = list.tail;
	next = list.head->linkBack;

	do {
		if (strcmp(curr->data.name, name) == 0) {
			if (curr == list.head && curr == list.tail) {
				list.head = list.tail = NULL;
				free(curr);

				return list;
			}
			else if (curr == list.head) {
				list.head = next;
				next->linkFront = list.tail;
				list.tail->linkBack = next;
			}
			else if (curr == list.tail) {
				list.tail = prev;
				prev->linkBack = list.head;
				list.head->linkFront = prev;
			}
			else {
				prev->linkBack = next;
				next->linkFront = prev;
			}

			free(curr);

			break;
		}
		else {
			prev = curr;
			curr = next;
			next = curr->linkBack;
		}
	} while (curr != list.head);

	return list;
}

List DeleteAll_SL(List list, const char* position) {
	if (list.head == NULL) return list;

	ListNode* prev, * curr, * next;
	curr = list.head;
	prev = list.tail;
	
	ListNode* startNode = list.head;
	int startDeleted = 0;
	int passedOnce = 0;

	do {
		next = curr->linkBack;

		if (strcmp(curr->data.position, position) == 0) {
			if (curr == startNode)
				startDeleted = 1;

			if (curr == list.head && curr == list.tail) {
				list.head = list.tail = NULL;
				free(curr);

				return list;
			}
			else if (curr == list.head) {
				list.head = next;
				next->linkFront = list.tail;
				list.tail->linkBack = next;
			}
			else if (curr == list.tail) {
				list.tail = prev;
				prev->linkBack = list.head;
				list.head->linkFront = prev;
			}
			else {
				prev->linkBack = next;
				next->linkFront = prev;
			}

			free(curr);
			curr = next;
		}
		else {
			prev = curr;
			curr = next;

			if (startDeleted) passedOnce = 1;
		}

		if (startDeleted && passedOnce && curr == list.head) break;

	} while (curr != startNode);

	return list;
}

void PrintAll_SL(List list) {
	if (list.head == NULL) return;

	ListNode* print = list.head;

	do {
		printf("%s\t%d\t%d\t%d\t%d\t%s\n", print->data.name, print->data.hp, print->data.mp, print->data.speed, print->data.range, print->data.position);
		print = print->linkBack;
	} while (print != list.head);
}

ListNode* FindMaxHp_SL(List list) {
	if (list.head == NULL) return NULL;

	ListNode* curr, * temp;
	curr = list.head;
	temp = curr;

	int currMaxHp = list.head->data.hp;

	do {
		if (curr->data.hp > currMaxHp) {
			currMaxHp = curr->data.hp;
			temp = curr;

			curr = curr->linkBack;
		}
		else
			curr = curr->linkBack;
	} while (curr != list.head);

	return temp;
}

List SortByHp_SL(List list) {
	if (list.head == NULL) return list;

	int swapped;
	ListNode* curr, * prev, * next;

	do {
		swapped = 0;

		curr = list.head;
		prev = NULL;
		next = curr->linkBack;

		do {
			if (curr->data.hp < next->data.hp) {
				swapped = 1;

				ListNode* nextNext = next->linkBack;

				if (prev == NULL) {
					list.head = next;
					next->linkFront = list.tail;
				}
				else {
					prev->linkBack = next;
					next->linkFront = prev;
				}

				next->linkBack = curr;
				curr->linkFront = next;
				curr->linkBack = nextNext;
				nextNext->linkFront = curr;

				if (curr->linkBack == list.head)
					list.tail = curr;

				list.tail->linkBack = list.head;
				list.head->linkFront = list.tail;

				prev = next;
				next = curr->linkBack;
			}
			else {
				prev = curr;
				curr = next;
				next = curr->linkBack;
			}
		} while (curr != list.tail);
	} while (swapped);

	return list;
}

int main() {
	LOL champ[SIZE];
	int champCnt = 0;
	char fileLine[SIZE];

	FILE* fp = fopen("testdata.txt", "r");

	if (fp == NULL) {
		printf("파일 열기 실패");
		return 0;
	}

	while (fgets(fileLine, sizeof(fileLine), fp) != NULL) {
		if (sscanf(fileLine, "%51[^\t]\t%d\t%d\t%d\t%d\t%21[^\n]", champ[champCnt].name, &champ[champCnt].hp, &champ[champCnt].mp, &champ[champCnt].speed, &champ[champCnt].range, champ[champCnt].position) == 6)
			champCnt++;
	}

	fclose(fp);

	List champLinkedList = Array2SLinkedList(champ, champCnt);

	while (1) {
		system("cls");

		int menuNum;
		char notMenuNum;
		char inputMenu[SIZE];

		char* printMenu[] = { "Exit", "Search", "Insert", "Delete", "DeleteAAll", "PrintAll", "FindMaxHp", "SortByHp" };

		for (int i = 0; i < COUNT(printMenu); i++)
			printf("%d. %s\n", i, printMenu[i]);
		printf("원하시는 옵션의 숫자를 입력해주세요: ");

		if (fgets(inputMenu, sizeof(inputMenu), stdin) == NULL)
			continue;

		if (sscanf(inputMenu, "%d %c", &menuNum, &notMenuNum) != 1 || menuNum < 0 || menuNum >= COUNT(printMenu)) {
			printf("잘못된 입력입니다. 옵션 내 하나의 숫자를 입력해주세요.");
			Sleep(3000);
			continue;
		}

		if (menuNum == 0) {
			FreeAll_SL(champLinkedList);
			printf("\n프로그램 종료\n");
			return 0;
		}

		switch (menuNum) {
		case 1: {
			if (champLinkedList.head == NULL) {
				printf("파일에 챔피언이 없습니다.");
				Sleep(3000);
				break;
			}

			char searchName[NAMELIMIT];
			char inputName[NAMELIMIT];

			printf("정보를 확인할 챔피언의 닉네임을 입력해주세요: ");

			fgets(inputName, sizeof(inputName), stdin);
			if (sscanf(inputName, "%51[^\n]", searchName) != 1) {
				printf("잘못된 입력입니다. 닉네임을 입력해주세요.");
				Sleep(3000);
				break;
			}

			ListNode* found = SearchName_SL(champLinkedList, searchName);

			if (found == NULL) {
				printf("없는 챔피언입니다.");
				Sleep(3000);
				break;
			}
			else {
				PrintNode(found);
				system("pause");
			}

			break;
		}
		case 2: {
			LOL newChamp;

			printf("추가할 챔피언의 정보를 입력해주세요.\n");

			printf("Name: ");

			char insertName[NAMELIMIT];

			fgets(insertName, sizeof(insertName), stdin);

			if (strchr(insertName, '\n') == NULL) {
				printf("닉네임은 최대 50글자까지 가능합니다.");
				Sleep(3000);
				while (getchar() != '\n');
				break;
			}

			if (sscanf(insertName, "%51[^\n]", newChamp.name) != 1) {
				printf("잘못된 입력입니다. 닉네임을 입력해주세요.");
				Sleep(3000);
				break;
			}

			ListNode* found = SearchName_SL(champLinkedList, newChamp.name);

			if (found) {
				printf("사용 중인 닉네임입니다.");
				Sleep(3000);
				break;
			}

			printf("Hp: ");

			char insertHp[SIZE];
			char notNewHp;

			fgets(insertHp, sizeof(insertHp), stdin);
			if (sscanf(insertHp, "%d %c", &newChamp.hp, &notNewHp) != 1 || newChamp.hp < 1) {
				printf("잘못된 입력입니다. 1 이상인 하나의 숫자를 입력해주세요.");
				Sleep(3000);
				break;
			}

			printf("Mp: ");

			char insertMp[SIZE];
			char notNewMp;

			fgets(insertMp, sizeof(insertMp), stdin);
			if (sscanf(insertMp, "%d %c", &newChamp.mp, &notNewMp) != 1 || newChamp.mp < 1) {
				printf("잘못된 입력입니다. 1 이상인 하나의 숫자를 입력해주세요.");
				Sleep(3000);
				break;
			}

			printf("Speed: ");

			char insertSpeed[SIZE];
			char notNewSpeed;

			fgets(insertSpeed, sizeof(insertSpeed), stdin);
			if (sscanf(insertSpeed, "%d %c", &newChamp.speed, &notNewSpeed) != 1 || newChamp.speed < 1) {
				printf("잘못된 입력입니다. 1 이상인 하나의 숫자를 입력해주세요.");
				Sleep(3000);
				break;
			}

			printf("Range: ");

			char insertRange[SIZE];
			char notNewRange;

			fgets(insertRange, sizeof(insertRange), stdin);
			if (sscanf(insertRange, "%d %c", &newChamp.range, &notNewRange) != 1 || newChamp.range < 1) {
				printf("잘못된 입력입니다. 1 이상인 하나의 숫자를 입력해주세요.");
				Sleep(3000);
				break;
			}

			printf("Position(top, jungle, mid, bottom, support): ");

			char insertPosition[SIZE];

			fgets(insertPosition, sizeof(insertPosition), stdin);
			if (sscanf(insertPosition, "%21[^\n]", newChamp.position) != 1 ||
				strcmp(newChamp.position, "top") != 0 &&
				strcmp(newChamp.position, "jungle") != 0 &&
				strcmp(newChamp.position, "mid") != 0 &&
				strcmp(newChamp.position, "bottom") != 0 &&
				strcmp(newChamp.position, "support") != 0) {
				printf("잘못된 입력입니다. top, jungle, mid, bottom, support 중 하나를 입력해주세요.");
				Sleep(3000);
				break;
			}

			champLinkedList = Insert_SL(champLinkedList, newChamp);

			FILE* fp2 = fopen("testdata.txt", "w");

			if (fp2 == NULL) {
				printf("파일 열기 실패");
				Sleep(3000);
				break;
			}

			ListNode* save = champLinkedList.head;

			do {
				fprintf(fp2, "%s\t%d\t%d\t%d\t%d\t%s\n", save->data.name, save->data.hp, save->data.mp, save->data.speed, save->data.range, save->data.position);
				save = save->linkBack;
			} while (save != champLinkedList.head);

			fclose(fp2);

			printf("추가 완료!");
			Sleep(3000);

			break;
		}
		case 3: {
			if (champLinkedList.head == NULL) {
				printf("파일에 챔피언이 없습니다.");
				Sleep(3000);
				break;
			}

			PrintAll_SL(champLinkedList);

			char nameDel[NAMELIMIT];
			char inputNameDel[NAMELIMIT];

			printf("삭제할 챔피언의 닉네임을 입력해주세요: ");

			fgets(inputNameDel, sizeof(inputNameDel), stdin);
			if (sscanf(inputNameDel, "%51[^\n]", nameDel) != 1) {
				printf("잘못된 입력입니다. 닉네임을 입력해주세요.");
				Sleep(3000);
				break;
			}

			ListNode* found = SearchName_SL(champLinkedList, nameDel);

			if (found == NULL) {
				printf("없는 챔피언입니다.");
				Sleep(3000);
				break;
			}
			else {
				champLinkedList = Delete_SL(champLinkedList, nameDel);

				if (champLinkedList.head == NULL) {
					printf("모든 챔피언이 삭제되었습니다.");
					Sleep(3000);
				}
				else {
					printf("삭제 완료!");
					Sleep(3000);
				}

				FILE* fp3 = fopen("testdata.txt", "w");

				if (fp3 == NULL) {
					printf("파일 열기 실패");
					Sleep(3000);
					break;
				}

				FilePrint(fp3, champLinkedList);
				fclose(fp3);
			}

			break;
		}
		case 4: {
			if (champLinkedList.head == NULL) {
				printf("파일에 챔피언이 없습니다.");
				Sleep(3000);
				break;
			}

			PrintAll_SL(champLinkedList);

			char posDel[POSLIMIT];
			char inputPosDel[POSLIMIT];

			printf("삭제할 포지션을 입력해주세요: ");

			fgets(inputPosDel, sizeof(inputPosDel), stdin);
			if (sscanf(inputPosDel, "%51[^\n]", posDel) != 1) {
				printf("잘못된 입력입니다. 닉네임을 입력해주세요.");
				Sleep(3000);
				break;
			}

			ListNode* found = SearchPos_SL(champLinkedList, posDel);

			if (found == NULL) {
				printf("없는 포지션입니다.");
				Sleep(3000);
				break;
			}
			else {
				champLinkedList = DeleteAll_SL(champLinkedList, posDel);

				if (champLinkedList.head == NULL) {
					printf("모든 챔피언이 삭제되었습니다.");
					Sleep(3000);
				}
				else {
					printf("해당 포지션인 챔피언 모두 삭제 완료!");
					Sleep(3000);
				}

				FILE* fp4 = fopen("testdata.txt", "w");

				if (fp4 == NULL) {
					printf("파일 열기 실패");
					Sleep(3000);
					break;
				}

				FilePrint(fp4, champLinkedList);
				fclose(fp4);
			}

			break;
		}
		case 5: {
			if (champLinkedList.head == NULL) {
				printf("파일에 챔피언이 없습니다.");
				Sleep(3000);
				break;
			}

			PrintAll_SL(champLinkedList);
			system("pause");

			break;
		}
		case 6: {
			if (champLinkedList.head == NULL) {
				printf("파일에 챔피언이 없습니다.");
				Sleep(3000);
				break;
			}

			ListNode* maxHpChamp = FindMaxHp_SL(champLinkedList);

			ListNode* sameMaxHp = champLinkedList.head;

			do {
				if (sameMaxHp->data.hp == maxHpChamp->data.hp) {
					PrintNode(sameMaxHp);
					printf("\n");
					sameMaxHp = sameMaxHp->linkBack;
				}
				else
					sameMaxHp = sameMaxHp->linkBack;
			} while (sameMaxHp != champLinkedList.head);

			system("pause");

			break;
		}
		case 7: {
			if (champLinkedList.head == NULL) {
				printf("파일에 챔피언이 없습니다.");
				Sleep(3000);
				break;
			}

			champLinkedList = SortByHp_SL(champLinkedList);

			PrintAll_SL(champLinkedList);
			system("pause");

			FILE* fp5 = fopen("testdata.txt", "w");

			if (fp5 == NULL) {
				printf("파일 열기 실패");
				Sleep(3000);
				break;
			}

			FilePrint(fp5, champLinkedList);
			fclose(fp5);

			break;
		}
		}
	}

	return 0;
}