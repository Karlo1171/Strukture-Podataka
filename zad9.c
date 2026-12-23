#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_VAL 11
#define MAX_VAL 89
#define FILE_NAME "inorder.txt"

typedef struct Node* Position;
typedef struct Node {
    int value;
    Position left;
    Position right;
} Node;

Position createNode(int value);
Position insert(Position root, int value);
int replace(Position root);
void inorder(Position root);
void inorderToFile(Position root, FILE* fp);
int writeInorderToFile(Position root, const char* filename, const char* mode, const char* label);
void freeTree(Position root);

int main(void)
{
    int predefined[] = { 2, 5, 7, 8, 11, 1, 4, 2, 3, 7 };
    int predefinedCount = (int)(sizeof(predefined) / sizeof(predefined[0]));
    int izbor = 0;
    int n = 0;
    int i = 0;
    int value = 0;
    Position root = NULL;

    srand((unsigned int)time(NULL));

    do {
        printf("\n=== Zadatak 9 - Binarno stablo ===\n");
        printf("1 - Predefinirani niz (a i b dio)\n");
        printf("2 - Slucajni brojevi u rasponu <10, 90> (c dio)\n");
        printf("3 - Izlaz\n");
        printf("Odabir: ");

        if (scanf("%d", &izbor) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            if (c == EOF) {
                break;
            }
            printf("Neispravan unos!\n");
            continue;
        }

        switch (izbor) {
        case 1:
            root = NULL;
            for (i = 0; i < predefinedCount; i++) {
                root = insert(root, predefined[i]);
            }

            printf("\nInorder nakon insert (Slika 1): ");
            inorder(root);
            printf("\n");
            writeInorderToFile(root, FILE_NAME, "w", "Inorder nakon insert (Slika 1): ");

            replace(root);

            printf("Inorder nakon replace (Slika 2): ");
            inorder(root);
            printf("\n");
            writeInorderToFile(root, FILE_NAME, "a", "Inorder nakon replace (Slika 2): ");

            printf("Rezultati su upisani u datoteku '%s'.\n", FILE_NAME);
            freeTree(root);
            root = NULL;
            break;

        case 2:
            printf("Unesite broj elemenata za generiranje: ");
            if (scanf("%d", &n) != 1 || n <= 0) {
                int c;
                while ((c = getchar()) != '\n' && c != EOF);
                printf("Neispravan broj elemenata!\n");
                break;
            }

            root = NULL;
            printf("\nGenerirani brojevi: ");
            for (i = 0; i < n; i++) {
                value = rand() % (MAX_VAL - MIN_VAL + 1) + MIN_VAL;
                printf("%d ", value);
                root = insert(root, value);
            }
            printf("\n");

            printf("Inorder nakon insert: ");
            inorder(root);
            printf("\n");
            writeInorderToFile(root, FILE_NAME, "w", "Inorder nakon insert: ");

            replace(root);

            printf("Inorder nakon replace: ");
            inorder(root);
            printf("\n");
            writeInorderToFile(root, FILE_NAME, "a", "Inorder nakon replace: ");

            printf("Rezultati su upisani u datoteku '%s'.\n", FILE_NAME);
            freeTree(root);
            root = NULL;
            break;

        case 3:
            printf("Izlaz iz programa...\n");
            break;

        default:
            printf("Nepoznata opcija!\n");
            break;
        }
    } while (izbor != 3);

    freeTree(root);
    return 0;
}

Position createNode(int value)
{
    Position newNode = (Position)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return NULL;
    }

    newNode->value = value;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

Position insert(Position root, int value)
{
    if (root == NULL) {
        return createNode(value);
    }

    if (value >= root->value) {
        root->left = insert(root->left, value);
    }
    else {
        root->right = insert(root->right, value);
    }

    return root;
}

int replace(Position root)
{
    int originalValue = 0;
    int leftSum = 0;
    int rightSum = 0;

    if (root == NULL) {
        return 0;
    }

    originalValue = root->value;
    leftSum = replace(root->left);
    rightSum = replace(root->right);

    root->value = leftSum + rightSum;
    return originalValue + root->value;
}

void inorder(Position root)
{
    if (root == NULL) {
        return;
    }

    inorder(root->left);
    printf("%d ", root->value);
    inorder(root->right);
}

void inorderToFile(Position root, FILE* fp)
{
    if (root == NULL) {
        return;
    }

    inorderToFile(root->left, fp);
    fprintf(fp, "%d ", root->value);
    inorderToFile(root->right, fp);
}

int writeInorderToFile(Position root, const char* filename, const char* mode, const char* label)
{
    FILE* fp = fopen(filename, mode);
    if (fp == NULL) {
        printf("Greska pri otvaranju datoteke '%s'!\n", filename);
        return -1;
    }

    if (label != NULL) {
        fprintf(fp, "%s", label);
    }
    inorderToFile(root, fp);
    fprintf(fp, "\n");

    fclose(fp);
    return 0;
}

void freeTree(Position root)
{
    if (root == NULL) {
        return;
    }

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}
