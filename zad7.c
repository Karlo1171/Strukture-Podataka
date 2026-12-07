#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 64

typedef struct _Directory* DirPosition;
typedef struct _Directory {
    char name[MAX_NAME];
    DirPosition sibling;
    DirPosition child;
} Directory;

typedef struct _Stack* StackPosition;
typedef struct _Stack {
    DirPosition dir;
    StackPosition next;
} Stack;

DirPosition createDir(char* name);
DirPosition insertDir(DirPosition firstChild, DirPosition newDir);
DirPosition findDir(DirPosition firstChild, char* name);
int push(StackPosition headStack, DirPosition dir);
DirPosition pop(StackPosition headStack);
void printStackPath(StackPosition node);
void printCurrentPath(StackPosition headStack, DirPosition current);
void listDir(DirPosition current);
void freeStack(StackPosition headStack);
void freeTree(DirPosition root);

int main(void)
{
    DirPosition root = createDir("C:");
    DirPosition current = root;
    Stack headStack = { .dir = NULL, .next = NULL };
    int izbor = 0;
    char naziv[MAX_NAME] = { 0 };
    DirPosition newDir = NULL;
    DirPosition target = NULL;

    if (root == NULL) {
        return -1;
    }

    do {
        printf("\nTrenutni direktorij: ");
        printCurrentPath(&headStack, current);
        printf("\n");
        printf("1 - md (novi direktorij)\n");
        printf("2 - cd dir (ulazak u pod-direktorij)\n");
        printf("3 - cd.. (povratak u prethodni direktorij)\n");
        printf("4 - dir (ispis sadrzaja direktorija)\n");
        printf("5 - izlaz\n");
        printf("Odabir: ");

        if (scanf("%d", &izbor) != 1) {
            while (getchar() != '\n');
            printf("Neispravan unos!\n");
            continue;
        }

        switch (izbor) {
        case 1:
            printf("Unesite naziv novog direktorija: ");
            scanf(" %63[^\n]", naziv);
            newDir = createDir(naziv);
            if (newDir != NULL) {
                current->child = insertDir(current->child, newDir);
            }
            break;

        case 2:
            printf("Unesite naziv pod-direktorija: ");
            scanf(" %63[^\n]", naziv);
            target = findDir(current->child, naziv);
            if (target == NULL) {
                printf("Direktorij '%s' ne postoji!\n", naziv);
            }
            else if (push(&headStack, current) == 0) {
                current = target;
            }
            break;

        case 3:
            target = pop(&headStack);
            if (target == NULL) {
                printf("Vec ste u korijenskom direktoriju!\n");
            }
            else {
                current = target;
            }
            break;

        case 4:
            listDir(current);
            break;

        case 5:
            printf("Izlaz iz programa...\n");
            break;

        default:
            printf("Nepoznata opcija!\n");
            break;
        }
    } while (izbor != 5);

    freeStack(&headStack);
    freeTree(root);
    return 0;
}

DirPosition createDir(char* name)
{
    DirPosition newDir = (DirPosition)malloc(sizeof(Directory));
    if (newDir == NULL) {
        printf("Greska pri alokaciji memorije za direktorij!\n");
        return NULL;
    }

    strcpy(newDir->name, name);
    newDir->sibling = NULL;
    newDir->child = NULL;

    return newDir;
}

DirPosition insertDir(DirPosition firstChild, DirPosition newDir)
{
    DirPosition temp = firstChild;

    if (firstChild == NULL) {
        return newDir;
    }

    if (strcmp(newDir->name, firstChild->name) == 0) {
        printf("Direktorij '%s' vec postoji!\n", newDir->name);
        free(newDir);
        return firstChild;
    }

    if (strcmp(newDir->name, firstChild->name) < 0) {
        newDir->sibling = firstChild;
        return newDir;
    }

    while (temp->sibling != NULL && strcmp(temp->sibling->name, newDir->name) < 0) {
        temp = temp->sibling;
    }

    if (temp->sibling != NULL && strcmp(temp->sibling->name, newDir->name) == 0) {
        printf("Direktorij '%s' vec postoji!\n", newDir->name);
        free(newDir);
        return firstChild;
    }

    newDir->sibling = temp->sibling;
    temp->sibling = newDir;
    return firstChild;
}

DirPosition findDir(DirPosition firstChild, char* name)
{
    DirPosition temp = firstChild;

    while (temp != NULL) {
        if (strcmp(temp->name, name) == 0) {
            return temp;
        }
        temp = temp->sibling;
    }

    return NULL;
}

int push(StackPosition headStack, DirPosition dir)
{
    StackPosition newNode = (StackPosition)malloc(sizeof(Stack));
    if (newNode == NULL) {
        printf("Greska pri alokaciji memorije za stog!\n");
        return -1;
    }

    newNode->dir = dir;
    newNode->next = headStack->next;
    headStack->next = newNode;
    return 0;
}

DirPosition pop(StackPosition headStack)
{
    StackPosition first = headStack->next;
    DirPosition dir = NULL;

    if (first == NULL) {
        return NULL;
    }

    dir = first->dir;
    headStack->next = first->next;
    free(first);
    return dir;
}

void printStackPath(StackPosition node)
{
    if (node == NULL) {
        return;
    }
    printStackPath(node->next);
    printf("%s\\", node->dir->name);
}

void printCurrentPath(StackPosition headStack, DirPosition current)
{
    printStackPath(headStack->next);
    printf("%s\\", current->name);
}

void listDir(DirPosition current)
{
    DirPosition temp = current->child;

    printf("\nSadrzaj direktorija '%s':\n", current->name);
    if (temp == NULL) {
        printf("  (prazan direktorij)\n");
        return;
    }

    while (temp != NULL) {
        printf("  <DIR> %s\n", temp->name);
        temp = temp->sibling;
    }
}

void freeStack(StackPosition headStack)
{
    while (headStack->next != NULL) {
        pop(headStack);
    }
}

void freeTree(DirPosition root)
{
    if (root == NULL) {
        return;
    }

    freeTree(root->child);
    freeTree(root->sibling);
    free(root);
}
