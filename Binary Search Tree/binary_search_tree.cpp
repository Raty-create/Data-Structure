#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>
#include <string.h>
#include <time.h>

#define NAME_LIMIT 22
#define POS_LIMIT 12
#define BATCH_SIZE 2000000
#define	COUNT(arr) (sizeof(arr) / sizeof(arr[0]))

typedef struct {
	char position[POS_LIMIT], name[NAME_LIMIT];
	int hp, attack, defesse;
} LOL_CHAMP_INFO;

typedef LOL_CHAMP_INFO element;

typedef struct SListNode {
	element data;
	struct SListNode* link;
} SListNode;

typedef struct {
	SListNode* head, * tail;
} SList;

typedef struct BTreeNode {
	element data;
	struct BTreeNode* left, * right;
} BTreeNode;

typedef struct {
	BTreeNode* root;
} BTree;

SList SinglyLinkedList() {
	SList sList = { NULL,NULL };

	FILE* fp = fopen("LOLDic.txt", "r");
	if (fp == NULL) {
		return sList;
	}

	LOL_CHAMP_INFO champ;

	SListNode* pool = (SListNode*)malloc(sizeof(SListNode) * BATCH_SIZE);
	int poolIndex = 0;

	while (fscanf(fp, "%s %s %d %d %d", champ.position, champ.name, &champ.hp, &champ.attack, &champ.defesse) == 5) {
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

	if (sList.tail != NULL)
		sList.tail->link = sList.head;

	fclose(fp);
	return sList;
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
		if (strcmp(left->data.name, right->data.name) > 0) {
			curr->link = left;
			left = left->link;
		}
		else {
			curr->link = right;
			right = right->link;
		}

		curr = curr->link;
	}

	if (left != NULL) {
		curr->link = left;
		left = left->link;
	}
	if (right != NULL) {
		curr->link = right;
		right = right->link;
	}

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

void SortByName_SL(SList* sList) {
	if (sList->head == NULL) return;

	sList->tail->link = NULL;
	sList->head = MergeSort_SL(sList->head);

	SListNode* node = sList->head;
	while (node->link != NULL)
		node = node->link;

	sList->tail = node;
	sList->tail->link = sList->head;
}

BTreeNode* btPool = NULL;
int btPoolIndex = 0;

BTreeNode* NewBTreeNode(element data) {
	if (btPool == NULL || btPoolIndex == BATCH_SIZE) {
		btPool = (BTreeNode*)malloc(sizeof(BTreeNode) * BATCH_SIZE);
		btPoolIndex = 0;
	}

	BTreeNode* node = &btPool[btPoolIndex++];
	node->data = data;
	node->left = node->right = NULL;

	return node;
}

BTreeNode* Insert_BT(BTreeNode* root, element data) {
	if (root == NULL)
		return NewBTreeNode(data);

	int cmp = strcmp(data.name, root->data.name);

	if (cmp < 0)
		root->left = Insert_BT(root->left, data);
	else if (cmp > 0)
		root->right = Insert_BT(root->right, data);

	return root;
}

BTree BinarySearchTree(SList* sListForBT) {
	BTree bTree = { NULL };

	if (sListForBT->head == NULL) return bTree;

	SListNode* node = sListForBT->head;
	do {
		bTree.root = Insert_BT(bTree.root, node->data);
		node = node->link;
	} while (node != sListForBT->head);

	return bTree;
}

BTreeNode* SearchByName_BT(BTreeNode* root, const char* name) {
	if (root == NULL) return root;

	int cmp = strcmp(name, root->data.name);

	if (cmp == 0)
		return root;
	else if (cmp < 0)
		return SearchByName_BT(root->left, name);
	else
		return SearchByName_BT(root->right, name);
}

BTreeNode* Delete_BT(BTreeNode* root, const char* name) {
	if (root == NULL) return root;

	int cmp = strcmp(name, root->data.name);

	if (cmp < 0)
		root->left = Delete_BT(root->left, name);
	else if (cmp > 0)
		root->right = Delete_BT(root->right, name);
	else {
		if (root->left == NULL && root->right == NULL)
			root = NULL;
		else if (root->left != NULL && root->right == NULL)
			root = root->left;
		else if (root->left == NULL && root->right != NULL)
			root = root->right;
		else {
			BTreeNode* rightMinNode = root->right;
			while (rightMinNode->left != NULL)
				rightMinNode = rightMinNode->left;

			root->data = rightMinNode->data;
			root->right = Delete_BT(root->right, rightMinNode->data.name);
		}
	}

	return root;
}

void PrintAll_BT(BTreeNode* root, FILE* fpBT) {
	if (root == NULL) return;

	PrintAll_BT(root->left, fpBT);
	fprintf(fpBT, "%s %s %d %d %d\n", root->data.position, root->data.name, root->data.hp, root->data.attack, root->data.defesse);
	PrintAll_BT(root->right, fpBT);
}

void SortByName_BT(BTreeNode* root, FILE* fpBT) {
	if (root == NULL) return;

	SortByName_BT(root->right, fpBT);
	fprintf(fpBT, "%s %s %d %d %d\n", root->data.position, root->data.name, root->data.hp, root->data.attack, root->data.defesse);
	SortByName_BT(root->left, fpBT);
}

int main() {
	printf("LOLDic.txt 파일에서 로드 중...");
	SList sList = SinglyLinkedList();
	SList sListForBT = SinglyLinkedList();

	if (sList.head == NULL || sListForBT.head == NULL) {
		printf("\nLOLDic.txt 파일 열기 실패");
		return 0;
	}

	int menuNum;
	char notMenuNum;
	char inputMenu[100];

	const char* printMenu[] = { "종료",
	"SortByName_SL() 수행시간 측정",
	"내부 자료구조를 BST 구조로 변경하기",
	"SearchByName_BT() 구현 및 수행시간 측정",
	"Insert_BT() 구현 및 수행시간 측정",
	"Delete_BT() 구현 및 수행시간 측정",
	"PrintAll_BT() 구현 및 수행시간 측정",
	"SortByName_BT() 구현 및 수행시간 측정" };

	FILE* fpSL, * fpBT;
	clock_t sStart, sEnd, btStart, btEnd;
	double sTime, btTime;

	BTree bTree = { NULL };

	while (TRUE) {
		system("cls");

		for (int i = 0; i < COUNT(printMenu); i++)
			printf("%d. %s\n", i, printMenu[i]);
		printf("원하시는 옵션의 숫자를 입력해주세요. (ex. 1): ");

		if (fgets(inputMenu, sizeof(inputMenu), stdin) == NULL) {
			printf("잘못된 입력입니다, 다시 입력해주세요.");
			Sleep(3000);
			continue;
		}
		if (sscanf(inputMenu, "%d %c", &menuNum, &notMenuNum) != 1 || menuNum < 0 || menuNum >= COUNT(printMenu)) {
			printf("잘못된 입력입니다, 범위 내의 숫자 하나를 입력해주세요.");
			Sleep(3000);
			continue;
		}

		switch (menuNum) {
		case 0:
			printf("\n프로그램을 종료합니다.\n");
			return 0;
		case 1: {
			printf("SortByName_SL() 수행 중...");

			sStart = clock();
			SortByName_SL(&sList);
			sEnd = clock();

			sTime = (double)(sEnd - sStart) / CLOCKS_PER_SEC;

			printf("\n\nSortByName_SL() 수행시간: %.6f초\n", sTime);

			printf("\noutput_SL.txt 파일에 결과 출력 중...");

			fpSL = fopen("output_SL.txt", "w");
			if (fpSL == NULL) {
				printf("output_SL.txt 파일 열기 실패");
				Sleep(3000);
				break;
			}

			SListNode* node = sList.head;
			do {
				fprintf(fpSL, "%s %s %d %d %d\n", node->data.position, node->data.name, node->data.hp, node->data.attack, node->data.defesse);
				node = node->link;
			} while (node != sList.head);

			fclose(fpSL);
			printf("\n\n정렬된 결과를 output_SL.txt 파일에 출력 완료!\n");

			system("pause");

			break;
		}
		case 2: {
			printf("내부 자료구조를 BST 구조로 변경 중...");

			btStart = clock();
			bTree = BinarySearchTree(&sListForBT);
			btEnd = clock();

			btTime = (double)(btEnd - btStart) / CLOCKS_PER_SEC;

			printf("\n\n내부 자료구조를 BST 구조로 변경 완료!\n");
			system("pause");

			break;
		}
		case 3: {
			char searchName[NAME_LIMIT];
			char inputName[NAME_LIMIT];

			printf("정보가 궁금한 챔피언의 닉네임을 입력해주세요: ");

			if (fgets(inputName, sizeof(inputName), stdin) == NULL) {
				printf("잘못된 입력입니다. 다시 입력해주세요.");
				Sleep(3000);
				break;
			}
			if (strchr(inputName, '\n') == NULL) {
				printf("닉네임은 최대 20글자까지 가능합니다.");
				Sleep(3000);
				while (getchar() != '\n');
				break;
			}
			if (sscanf(inputName, "%21[^\n]", searchName) != 1) {
				printf("잘못된 입력입니다. 다시 입력해주세요.");
				Sleep(3000);
				break;
			}

			printf("SearchByName_BT() 수행 중...");

			btStart = clock();
			BTreeNode* found = SearchByName_BT(bTree.root, searchName);
			btEnd = clock();

			btTime = (double)(btEnd - btStart) / CLOCKS_PER_SEC;

			if (found == NULL) {
				printf("\n\n존재하지 않는 챔피언입니다.\n");
				printf("SearchByName_BT() 수행시간: %.6f초\n", btTime);
				system("pause");

				break;
			}
			else {
				printf("\n\n%s %s %d %d %d\n", found->data.position, found->data.name, found->data.hp, found->data.attack, found->data.defesse);
				printf("SearchByName_BT() 수행시간: %.6f초\n", btTime);
				system("pause");
			}

			break;
		}
		case 4: {
			element newChamp;

			printf("추가할 챔피언의 정보를 입력해주세요.\n");

			printf("Position (TOP, JUNGLE, MID, ADCARRY, SUPPORTER): ");

			char insertPos[POS_LIMIT];

			if (fgets(insertPos, sizeof(insertPos), stdin) == NULL) {
				printf("잘못된 입력입니다. 포지션을 입력해주세요.");
				Sleep(3000);
				break;
			}
			if (strchr(insertPos, '\n') == NULL) {
				printf("포지션은 최대 10글자까지 가능합니다.");
				Sleep(3000);
				while (getchar() != '\n');
				break;
			}
			if (sscanf(insertPos, "%12[^\n]", newChamp.position) != 1 ||
				strcmp(newChamp.position, "TOP") != 0 &&
				strcmp(newChamp.position, "JUNGLE") != 0 &&
				strcmp(newChamp.position, "MID") != 0 &&
				strcmp(newChamp.position, "ADCARRY") != 0 &&
				strcmp(newChamp.position, "SUPPORTER") != 0) {
				printf("잘못된 입력입니다. TOP, JUNGLE, MID, ADCARRY, SUPPORTER 중 하나의 포지션을 입력해주세요.");
				Sleep(3000);
				break;
			}

			printf("Name: ");

			char insertName[NAME_LIMIT];

			if (fgets(insertName, sizeof(insertName), stdin) == NULL) {
				printf("잘못된 입력입니다. 닉네임을 입력해주세요.");
				Sleep(3000);
				break;
			}
			if (strchr(insertName, '\n') == NULL) {
				printf("닉네임은 최대 20글자까지 가능합니다.");
				Sleep(3000);
				while (getchar() != '\n');
				break;
			}
			if (sscanf(insertName, "%21[^\n]", newChamp.name) != 1) {
				printf("잘못된 입력입니다. 다시 입력해주세요.");
				Sleep(3000);
				break;
			}

			BTreeNode* found = SearchByName_BT(bTree.root, newChamp.name);
			if (found != NULL) {
				printf("이미 사용 중인 닉네임입니다.");
				Sleep(3000);
				break;
			}

			printf("Hp: ");

			char notNewHp;
			char insertHp[100];

			if (fgets(insertHp, sizeof(insertHp), stdin) == NULL) {
				printf("잘못된 입력입니다. 체력값을 입력해주세요.");
				Sleep(3000);
				break;
			}
			if (sscanf(insertHp, "%d %c", &newChamp.hp, &notNewHp) != 1 || newChamp.hp < 1) {
				printf("잘못된 입력입니다. 1 이상인 하나의 숫자를 입력해주세요.");
				Sleep(3000);
				break;
			}

			printf("Attack: ");

			char notNewAttack;
			char insertAttack[100];

			if (fgets(insertAttack, sizeof(insertAttack), stdin) == NULL) {
				printf("잘못된 입력입니다. 공격력값을 입력해주세요.");
				Sleep(3000);
				break;
			}
			if (sscanf(insertAttack, "%d %c", &newChamp.attack, &notNewAttack) != 1 || newChamp.attack < 1) {
				printf("잘못된 입력입니다. 1 이상인 하나의 숫자를 입력해주세요.");
				Sleep(3000);
				break;
			}

			printf("Defense: ");

			char notNewDefense;
			char insertDefense[100];

			if (fgets(insertDefense, sizeof(insertDefense), stdin) == NULL) {
				printf("잘못된 입력입니다. 방어력값을 입력해주세요.");
				Sleep(3000);
				break;
			}
			if (sscanf(insertDefense, "%d %c", &newChamp.defesse, &notNewDefense) != 1 || newChamp.defesse < 1) {
				printf("잘못된 입력입니다. 1 이상인 하나의 숫자를 입력해주세요.");
				Sleep(3000);
				break;
			}

			printf("\nInsert_BT() 수행 중...");

			btStart = clock();
			bTree.root = Insert_BT(bTree.root, newChamp);
			btEnd = clock();

			btTime = (double)(btEnd - btStart) / CLOCKS_PER_SEC;

			printf("\n\n추가 완료!\n");
			printf("Insert_BT() 수행시간: %.6f초\n", btTime);;

			printf("\n바뀐 결과를 output_BST.txt 파일에 저장 중...");

			fpBT = fopen("output_BST.txt", "w");
			if (fpBT == NULL) {
				printf("output_BST.txt 파일 열기 실패");
				Sleep(3000);
				break;
			}
			PrintAll_BT(bTree.root, fpBT);
			fclose(fpBT);

			printf("\n\noutput_BST.txt 업데이트 완료!\n");
			system("pause");

			break;
		}
		case 5: {
			char deleteName[NAME_LIMIT];
			char inputName[NAME_LIMIT];

			printf("삭제할 챔피언의 닉네임을 입력해주세요: ");

			if (fgets(inputName, sizeof(inputName), stdin) == NULL) {
				printf("잘못된 입력입니다. 닉네임을 입력해주세요.");
				Sleep(3000);
				break;
			}
			if (strchr(inputName, '\n') == NULL) {
				printf("닉네임은 최대 20글자까지 가능합니다.");
				Sleep(3000);
				while (getchar() != '\n');
				break;
			}
			if (sscanf(inputName, "%21[^\n]", deleteName) != 1) {
				printf("잘못된 입력입니다. 다시 입력해주세요.");
				Sleep(3000);
				break;
			}

			BTreeNode* found = SearchByName_BT(bTree.root, deleteName);
			if (found == NULL) {
				printf("존재하지 않는 챔피언입니다.");
				Sleep(3000);
				break;
			}
			else {
				printf("Delete_BT() 수행 중...");

				btStart = clock();
				bTree.root = Delete_BT(bTree.root, deleteName);
				btEnd = clock();

				btTime = (double)(btEnd - btStart) / CLOCKS_PER_SEC;

				printf("\n\n삭제 완료!\n");
				printf("Delete_BT() 수행시간: %.6f초\n", btTime);

				printf("\n바뀐 결과를 output_BST.txt 파일에 저장 중...");

				fpBT = fopen("output_BST.txt", "w");
				if (fpBT == NULL) {
					printf("output_BST.txt 파일 열기 실패");
					Sleep(3000);
					break;
				}
				PrintAll_BT(bTree.root, fpBT);
				fclose(fpBT);

				printf("\n\noutput_BST.txt 업데이트 완료!\n");
				system("pause");
			}

			break;
		}
		case 6: {
			printf("PrintAll_BT() 수행 및 output_BST.txt 파일에 출력 중...");

			fpBT = fopen("output_BST.txt", "w");
			if (fpBT == NULL) {
				printf("output_BST.txt 파일 열기 실패");
				Sleep(3000);
				break;
			}

			btStart = clock();
			PrintAll_BT(bTree.root, fpBT);
			btEnd = clock();

			fclose(fpBT);

			btTime = (double)(btEnd - btStart) / CLOCKS_PER_SEC;

			printf("\n\noutput_BST.txt 파일에 출력 완료!\n");
			printf("PrintAll_BT() 수행시간: %.6f초\n", btTime);
			system("pause");

			break;
		}
		case 7: {
			printf("SortByName_BT() 수행 및 output_BST.txt 파일에 출력 중...");

			fpBT = fopen("output_BST.txt", "w");
			if (fpBT == NULL) {
				printf("output_BST.txt 파일 열기 실패");
				Sleep(3000);
				break;
			}

			btStart = clock();
			SortByName_BT(bTree.root, fpBT);
			btEnd = clock();

			fclose(fpBT);

			btTime = (double)(btEnd - btStart) / CLOCKS_PER_SEC;

			printf("\n\noutput_BST.txt 파일에 출력 완료!\n");
			printf("SortByName_BT() 수행시간: %.6f초\n", btTime);
			system("pause");

			break;
		}
		}
	}

	return 0;
}