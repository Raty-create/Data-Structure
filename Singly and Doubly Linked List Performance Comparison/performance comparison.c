#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>
#include <string.h>
#include <time.h>

#define NAME_LIMIT 20
#define POS_LIMIT 10
#define BATCH_SIZE 10000
#define COUNT(arr) (sizeof(arr) / sizeof(arr[0]))

typedef struct {
	char position[POS_LIMIT], name[NAME_LIMIT];
	int hp, attack, defense;
} LOL_CHAMP_INFO;

typedef LOL_CHAMP_INFO element;

typedef struct SListNode {
	element data;
	struct SListNode* link;
} SListNode;

typedef struct {
	SListNode* head;
	SListNode* tail;
} SList;

typedef struct DListNode {
	element data;
	struct DListNode* linkFront;
	struct DListNode* linkBack;
} DListNode;

typedef struct {
	DListNode* head;
	DListNode* tail;
} DList;

SList SinglyLinkedList() {
	SList sList = { NULL,NULL };

	FILE* fp = fopen("LOLDic.txt", "r");
	if (fp == NULL) {
		printf("파일 열기 실패");
		Sleep(3000);
		return sList;
	}

	printf("LOLDic.txt에서 파일 로드 중...");

	LOL_CHAMP_INFO champ;

	SListNode* pool = (SListNode*)malloc(sizeof(SListNode) * BATCH_SIZE);
	int poolIndex = 0;

	while (fscanf(fp, "%s %s %d %d %d", champ.position, champ.name, &champ.hp, &champ.attack, &champ.defense) == 5) {
		if (poolIndex == BATCH_SIZE) {
			pool = (SListNode*)malloc(sizeof(SListNode) * BATCH_SIZE);
			poolIndex = 0;
		}

		SListNode* newNode = &pool[poolIndex++];
		newNode->data = champ;

		if (sList.head == NULL) {
			sList.head = sList.tail = newNode;
			newNode->link = NULL;
		}
		else {
			sList.tail->link = newNode;
			sList.tail = newNode;
		}
	}

	sList.tail->link = sList.head;

	fclose(fp);
	return sList;
}

DList DoublyLinkedList() {
	DList dList = { NULL,NULL };

	FILE* fp = fopen("LOLDic.txt", "r");
	if (fp == NULL) {
		printf("파일 열기 실패");
		Sleep(3000);
		return dList;
	}

	LOL_CHAMP_INFO champ;

	DListNode* pool = (DListNode*)malloc(sizeof(DListNode) * BATCH_SIZE);
	int poolIndex = 0;

	while (fscanf(fp, "%s %s %d %d %d", champ.position, champ.name, &champ.hp, &champ.attack, &champ.defense) == 5) {
		if (poolIndex == BATCH_SIZE) {
			pool = (DListNode*)malloc(sizeof(DListNode) * BATCH_SIZE);
			poolIndex = 0;
		}

		DListNode* newNode = &pool[poolIndex++];
		newNode->data = champ;

		if (dList.head == NULL) {
			dList.head = dList.tail = newNode;
			newNode->linkFront = NULL;
			newNode->linkBack = NULL;
		}
		else {
			dList.tail->linkBack = newNode;
			newNode->linkFront = dList.tail;
			newNode->linkBack = NULL;
			dList.tail = newNode;
		}
	}

	dList.tail->linkBack = dList.head;
	dList.head->linkFront = dList.tail;

	fclose(fp);
	return dList;
}

void PrintAll_SL(SList sList, FILE* fpSL) {
	if (sList.head == NULL) return;

	char buf[BATCH_SIZE * 60];
	int offset = 0;

	SListNode* curr = sList.head;

	do {
		offset += sprintf(buf + offset, "%s %s %d %d %d\n", curr->data.position, curr->data.name, curr->data.hp, curr->data.attack, curr->data.defense);

		if (offset >= (BATCH_SIZE - 1) * 60) {
			fwrite(buf, 1, offset, fpSL);
			offset = 0;
		}

		curr = curr->link;
	} while (curr != sList.head);

	if (offset > 0) fwrite(buf, 1, offset, fpSL);
}

void PrintAll_DL(DList dList, FILE* fpDL) {
	if (dList.head == NULL) return;

	char buf[BATCH_SIZE * 60];
	int offset = 0;

	DListNode* curr = dList.head;

	do {
		offset += sprintf(buf + offset, "%s %s %d %d %d\n", curr->data.position, curr->data.name, curr->data.hp, curr->data.attack, curr->data.defense);

		if (offset >= (BATCH_SIZE - 1) * 60) {
			fwrite(buf, 1, offset, fpDL);
			offset = 0;
		}

		curr = curr->linkBack;
	} while (curr != dList.head);

	if (offset > 0) fwrite(buf, 1, offset, fpDL);
}

SListNode* GetMiddle_SL(SListNode* head) {
	SListNode* slow, * fast;

	slow = fast = head;

	while (fast->link != NULL && fast->link->link != NULL) {
		slow = slow->link;
		fast = fast->link->link;
	}

	return slow;
}

SListNode* Merge_SL(SListNode* left, SListNode* right) {
	SListNode dummy;
	SListNode* curr = &dummy;
	dummy.link = NULL;

	while (left != NULL && right != NULL) {
		if (left->data.hp >= right->data.hp) {
			curr->link = left;
			left = left->link;
		}
		else {
			curr->link = right;
			right = right->link;
		}

		curr = curr->link;
	}

	if (left != NULL) curr->link = left;
	if (right != NULL) curr->link = right;

	return dummy.link;
}

SListNode* MergeSort_SL(SListNode* head) {
	if (head == NULL || head->link == NULL) return head;

	SListNode* mid, * half, * left, * right;

	mid = GetMiddle_SL(head);
	half = mid->link;
	mid->link = NULL;

	left = MergeSort_SL(head);
	right = MergeSort_SL(half);

	return Merge_SL(left, right);
}

void SortByHP_SL(SList* sList) {
	if (sList->head == NULL) return;

	sList->tail->link = NULL;
	sList->head = MergeSort_SL(sList->head);

	SListNode* node = sList->head;
	while (node->link != NULL)
		node = node->link;

	sList->tail = node;
	sList->tail->link = sList->head;
}

DListNode* GetMiddle_DL(DListNode* head) {
	DListNode* slow, * fast;

	slow = fast = head;

	while (fast->linkBack != NULL && fast->linkBack->linkBack != NULL) {
		slow = slow->linkBack;
		fast = fast->linkBack->linkBack;
	}

	return slow;
}

DListNode* Merge_DL(DListNode* left, DListNode* right) {
	DListNode dummy;
	DListNode* curr = &dummy;
	dummy.linkFront = NULL;
	dummy.linkBack = NULL;

	while (left != NULL && right != NULL) {
		if (left->data.hp >= right->data.hp) {
			curr->linkBack = left;
			left->linkFront = curr;
			left = left->linkBack;
		}
		else {
			curr->linkBack = right;
			right->linkFront = curr;
			right = right->linkBack;
		}

		curr = curr->linkBack;
	}

	if (left != NULL) {
		curr->linkBack = left;
		left->linkFront = curr;
	}
	if (right != NULL) {
		curr->linkBack = right;
		right->linkFront = curr;
	}

	return dummy.linkBack;
}

DListNode* MergeSort_DL(DListNode* head) {
	if (head == NULL || head->linkBack == NULL) return head;

	DListNode* mid, * half, * left, * right;

	mid = GetMiddle_DL(head);
	half = mid->linkBack;
	mid->linkBack = NULL;

	left = MergeSort_DL(head);
	right = MergeSort_DL(half);

	return Merge_DL(left, right);
}

void SortByHP_DL(DList* dList) {
	if (dList->head == NULL) return;

	dList->head->linkFront = NULL;
	dList->tail->linkBack = NULL;
	dList->head = MergeSort_DL(dList->head);

	DListNode* node = dList->head;
	while (node->linkBack != NULL)
		node = node->linkBack;

	dList->tail = node;
	dList->tail->linkBack = dList->head;
	dList->head->linkFront = dList->tail;
}

SListNode* FindMaxHP_SL(SList sList) {
	if (sList.head == NULL) return NULL;

	SListNode* curr, * temp;
	curr = temp = sList.head;

	int currMaxHp = sList.head->data.hp;

	do {
		if (curr->data.hp >= currMaxHp) {
			currMaxHp = curr->data.hp;
			temp = curr;
		}

		curr = curr->link;
	} while (curr != sList.head);

	return temp;
}

DListNode* FindMaxHP_DL(DList dList) {
	if (dList.head == NULL) return NULL;

	DListNode* curr, * temp;
	curr = temp = dList.head;

	int currMaxHp = dList.head->data.hp;

	do {
		if (curr->data.hp >= currMaxHp) {
			currMaxHp = curr->data.hp;
			temp = curr;
		}

		curr = curr->linkBack;
	} while (curr != dList.head);

	return temp;
}

int main() {
	SList sList = SinglyLinkedList();
	if (sList.head == NULL)
		return -1;
	DList dList = DoublyLinkedList();
	if (dList.head == NULL)
		return -1;

	int menuNum;
	char notMenuNum;
	char inputMenu[100];

	const char* printMenu[] = { "종료",
	"PrintAll_SL / PrintAll_DL 수행시간 비교",
	"SortByHP_SL / SortByHP_DL 수행시간 비교",
	"FindByHP_SL / FindByHP_DL 수행시간 비교" };

	FILE* fpSL, * fpDL;
	clock_t sStart, sEnd, dStart, dEnd;
	double sTime, dTime;
	SListNode* SL_maxHpChamp;
	DListNode* DL_maxHpChamp;

	while (TRUE) {
		system("cls");

		for (int i = 0; i < COUNT(printMenu); i++)
			printf("%d. %s\n", i, printMenu[i]);
		printf("원하시는 옵션의 숫자를 입력해주세요. (ex. 1): ");

		if (fgets(inputMenu, sizeof(inputMenu), stdin) == NULL) {
			printf("잘못된 입력입니다. 숫자를 입력해주세요.");
			Sleep(3000);
			continue;
		}

		if (sscanf(inputMenu, "%d %c", &menuNum, &notMenuNum) != 1 || menuNum < 0 || menuNum >= COUNT(printMenu)) {
			printf("잘못된 입력입니다. 옵션 내의 숫자 하나를 입력해주세요.");
			Sleep(3000);
			continue;
		}

		switch (menuNum) {
		case 0:
			printf("\n프로그램을 종료합니다.\n");
			return 0;
		case 1:
			printf("output_SL.txt 파일에 출력 중...");
			fpSL = fopen("output_SL.txt", "w");
			sStart = clock();
			PrintAll_SL(sList, fpSL);
			sEnd = clock();
			fclose(fpSL);

			printf("\noutput_DL.txt 파일에 출력 중...");
			fpDL = fopen("output_DL.txt", "w");
			dStart = clock();
			PrintAll_DL(dList, fpDL);
			dEnd = clock();
			fclose(fpDL);

			sTime = (double)(sEnd - sStart) / CLOCKS_PER_SEC;
			dTime = (double)(dEnd - dStart) / CLOCKS_PER_SEC;

			printf("\n\nPrintAll_SL 수행시간: %.6f초\n", sTime);
			printf("PrintAll_DL 수행시간: %.6f초\n", dTime);

			system("pause");
			break;

		case 2:
			printf("SortByHP_SL 수행 중...");
			sStart = clock();
			SortByHP_SL(&sList);
			sEnd = clock();

			printf("\nSortByHP_DL 수행 중...");
			dStart = clock();
			SortByHP_DL(&dList);
			dEnd = clock();

			sTime = (double)(sEnd - sStart) / CLOCKS_PER_SEC;
			dTime = (double)(dEnd - dStart) / CLOCKS_PER_SEC;

			printf("\n\nSortByHP_SL 수행시간: %.6f초\n", sTime);
			printf("SortByHP_DL 수행시간: %.6f초\n", dTime);

			system("pause");
			break;

		case 3:
			printf("FindMaxHP_SL 수행 중...");
			sStart = clock();
			SL_maxHpChamp = FindMaxHP_SL(sList);
			sEnd = clock();

			printf("\nFindMaxHP_DL 수행 중...");
			dStart = clock();
			DL_maxHpChamp = FindMaxHP_DL(dList);
			dEnd = clock();

			sTime = (double)(sEnd - sStart) / CLOCKS_PER_SEC;
			dTime = (double)(dEnd - dStart) / CLOCKS_PER_SEC;

			printf("\n\nFindMaxHP_SL 결과, 체력이 가장 많은 챔피언\n");
			printf("%s %s %d %d %d\n", SL_maxHpChamp->data.position, SL_maxHpChamp->data.name, SL_maxHpChamp->data.hp, SL_maxHpChamp->data.attack, SL_maxHpChamp->data.defense);
			printf("FindMaxHP_SL 수행시간: %.6f초\n\n", sTime);

			printf("FindMaxHP_DL 결과, 체력이 가장 많은 챔피언\n");
			printf("%s %s %d %d %d\n", DL_maxHpChamp->data.position, DL_maxHpChamp->data.name, DL_maxHpChamp->data.hp, DL_maxHpChamp->data.attack, DL_maxHpChamp->data.defense);
			printf("FindMaxHP_DL 수행시간: %.6f초\n", dTime);

			system("pause");
			break;
		}
	}

	return 0;
}