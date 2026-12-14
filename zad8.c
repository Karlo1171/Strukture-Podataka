#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct Node* Position;
typedef struct Node {
    int value;
    Position left;
    Position right;
} Node;

Position createNode(int value);
Position insert(Position root, int value);
Position find(Position root, int value);
Position findMin(Position root);
Position deleteNode(Position root, int value);
void inorder(Position root);
void preorder(Position root);
void postorder(Position root);
int treeHeight(Position root);
void printLevel(Position root, int level);
void levelOrder(Position root);
void freeTree(Position root);

int main(void)
{
    Position root = NULL;
    Position found = NULL;
    int izbor = 0;
    int value = 0;

    do {
        printf("\n=== Binarno stablo pretrazivanja ===\n");
        printf("1 - Unos novog elementa\n");
        printf("2 - Pronalazenje elementa\n");
        printf("3 - Brisanje elementa\n");
        printf("4 - Inorder ispis\n");
        printf("5 - Preorder ispis\n");
        printf("6 - Postorder ispis\n");
        printf("7 - Level order ispis\n");
        printf("8 - Izlaz\n");
        printf("Odabir: ");

        if (scanf("%d", &izbor) != 1) {
            while (getchar() != '\n');
            printf("Neispravan unos!\n");
            continue;
        }

        switch (izbor) {
        case 1:
            printf("Unesite vrijednost: ");
            if (scanf("%d", &value) == 1) {
                root = insert(root, value);
            }
            break;

        case 2:
            printf("Unesite trazenu vrijednost: ");
            if (scanf("%d", &value) == 1) {
                found = find(root, value);
                if (found != NULL) {
                    printf("Element %d je pronaden u stablu.\n", found->value);
                }
                else {
                    printf("Element %d ne postoji u stablu.\n", value);
                }
            }
            break;

        case 3:
            printf("Unesite vrijednost za brisanje: ");
            if (scanf("%d", &value) == 1) {
                root = deleteNode(root, value);
            }
            break;

        case 4:
            printf("Inorder: ");
            if (root == NULL) printf("(prazno)");
            else inorder(root);
            printf("\n");
            break;

        case 5:
            printf("Preorder: ");
            if (root == NULL) printf("(prazno)");
            else preorder(root);
            printf("\n");
            break;

        case 6:
            printf("Postorder: ");
            if (root == NULL) printf("(prazno)");
            else postorder(root);
            printf("\n");
            break;

        case 7:
            printf("Level order: ");
            if (root == NULL) printf("(prazno)");
            else levelOrder(root);
            printf("\n");
            break;

        case 8:
            printf("Izlaz iz programa...\n");
            break;

        default:
            printf("Nepoznata opcija!\n");
            break;
        }
    } while (izbor != 8);

    freeTree(root);
    return 0;
}

Position createNode(int value)
{
    Position novi = (Position)malloc(sizeof(Node));
    if (novi == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return NULL;
    }

    novi->value = value;
    novi->left = NULL;
    novi->right = NULL;

    return novi;
}

Position insert(Position root, int value)
{
    Position novi = createNode(value);
    Position q = root;

    if (novi == NULL) {
        return root;
    }

    if (root == NULL) {
        return novi;
    }

    while (1) {
        if (value < q->value) {
            if (q->left == NULL) {
                q->left = novi;
                break;
            }
            q = q->left;
        }
        else if (value > q->value) {
            if (q->right == NULL) {
                q->right = novi;
                break;
            }
            q = q->right;
        }
        else {
            printf("Element %d vec postoji u stablu!\n", value);
            free(novi);
            break;
        }
    }

    return root;
}

Position find(Position root, int value)
{
    Position q = root;

    while (q != NULL) {
        if (value == q->value) {
            return q;
        }
        else if (value < q->value) {
            q = q->left;
        }
        else {
            q = q->right;
        }
    }

    return NULL;
}

Position findMin(Position root)
{
    while (root != NULL && root->left != NULL) {
        root = root->left;
    }
    return root;
}

Position deleteNode(Position root, int value)
{
    Position temp = NULL;

    if (root == NULL) {
        printf("Element %d ne postoji u stablu!\n", value);
        return NULL;
    }

    if (value < root->value) {
        root->left = deleteNode(root->left, value);
    }
    else if (value > root->value) {
        root->right = deleteNode(root->right, value);
    }
    else {
        if (root->left == NULL) {
            temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL) {
            temp = root->left;
            free(root);
            return temp;
        }

        temp = findMin(root->right);
        root->value = temp->value;
        root->right = deleteNode(root->right, temp->value);
    }

    return root;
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

void preorder(Position root)
{
    if (root == NULL) {
        return;
    }
    printf("%d ", root->value);
    preorder(root->left);
    preorder(root->right);
}

void postorder(Position root)
{
    if (root == NULL) {
        return;
    }
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->value);
}

int treeHeight(Position root)
{
    int leftH = 0;
    int rightH = 0;

    if (root == NULL) {
        return 0;
    }

    leftH = treeHeight(root->left);
    rightH = treeHeight(root->right);

    return (leftH > rightH ? leftH : rightH) + 1;
}

void printLevel(Position root, int level)
{
    if (root == NULL) {
        return;
    }
    if (level == 1) {
        printf("%d ", root->value);
    }
    else {
        printLevel(root->left, level - 1);
        printLevel(root->right, level - 1);
    }
}

void levelOrder(Position root)
{
    int h = treeHeight(root);
    int i = 0;

    for (i = 1; i <= h; i++) {
        printLevel(root, i);
    }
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
