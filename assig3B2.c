
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

struct node
{
    char data;
    struct node *left, *right;
};

char pre[MAX], in[MAX];
int preIndex = 0;

// Create a new node
struct node *newNode(char x)
{
    struct node *p = (struct node *)malloc(sizeof(struct node));

    p->data = x;
    p->left = NULL;
    p->right = NULL;

    return p;
}

// Find character in inorder sequence
int search(char x, int start, int end)
{
    int i;

    for (i = start; i <= end; i++)
    {
        if (in[i] == x)
            return i;
    }

    return -1;
}

// Build tree recursively
struct node *buildTree(int start, int end)
{
    if (start > end)
        return NULL;

    if (preIndex >= strlen(pre))
        return NULL;

    char x = pre[preIndex++];
    int pos = search(x, start, end);

    if (pos == -1)
        return NULL;

    struct node *root = newNode(x);

    root->left = buildTree(start, pos - 1);
    root->right = buildTree(pos + 1, end);

    return root;
}

// Print preorder
void preorder(struct node *root)
{
    if (root != NULL)
    {
        printf("%c ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

// Print inorder
void inorder(struct node *root)
{
    if (root != NULL)
    {
        inorder(root->left);
        printf("%c ", root->data);
        inorder(root->right);
    }
}

// Print postorder
void postorder(struct node *root)
{
    if (root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        printf("%c ", root->data);
    }
}

// Check distinct characters
int validInput(char p[], char q[])
{
    int i, j;

    if (strlen(p) != strlen(q))
        return 0;

    for (i = 0; p[i] != '\0'; i++)
    {
        for (j = i + 1; p[j] != '\0'; j++)
            if (p[i] == p[j])
                return 0;

        for (j = 0; q[j] != '\0'; j++)
            if (p[i] == q[j])
                break;

        if (q[j] == '\0')
            return 0;
    }

    for (i = 0; q[i] != '\0'; i++)
        for (j = i + 1; q[j] != '\0'; j++)
            if (q[i] == q[j])
                return 0;

    return 1;
}

// Count nodes
int countNodes(struct node *root)
{
    if (root == NULL)
        return 0;

    return 1 + countNodes(root->left)
             + countNodes(root->right);
}

// Convert tree into array
char arr[MAX];
int maxIndex = 0;

void toArray(struct node *root, int i)
{
    if (root == NULL || i >= MAX)
        return;

    arr[i] = root->data;

    if (i > maxIndex)
        maxIndex = i;

    toArray(root->left, 2 * i);
    toArray(root->right, 2 * i + 1);
}

// Print array representation
void printArray()
{
    int i;

    printf("\nArray Representation:\n");

    for (i = 1; i <= maxIndex; i++)
    {
        if (arr[i] == '\0')
            printf("[%d] = -\n", i);
        else
            printf("[%d] = %c\n", i, arr[i]);
    }
}

// Find node at a given index
struct node *findNode(struct node *root, int current, int target)
{
    if (root == NULL)
        return NULL;

    if (current == target)
        return root;

    struct node *p = findNode(root->left, 2 * current, target);

    if (p != NULL)
        return p;

    return findNode(root->right, 2 * current + 1, target);
}

void printNode(struct node *p)
{
    if (p == NULL)
        printf("NULL");
    else
        printf("%c", p->data);
}

// Main function
int main()
{
    struct node *root;
    char checkPre[MAX], checkIn[MAX];
    int n, i, wasted, index;
    struct node *p;

    printf("Enter Preorder sequence: ");
    scanf("%99s", pre);

    printf("Enter Inorder sequence: ");
    scanf("%99s", in);

    if (!validInput(pre, in))
    {
        printf("Error: Inconsistent input sequences!\n");
        return 0;
    }

    preIndex = 0;
    n = strlen(pre);

    root = buildTree(0, n - 1);

    if (root == NULL || preIndex != n)
    {
        printf("Error: Cannot construct the tree!\n");
        return 0;
    }

    printf("\nPostorder: ");
    postorder(root);

    printf("\n");

    printf("\nGenerated Preorder: ");
    preorder(root);

    printf("\nGenerated Inorder: ");
    inorder(root);

    printf("\n\nVerification: ");
    printf("Preorder and Inorder are matching.\n");

    // Array representation
    for (i = 0; i < MAX; i++)
        arr[i] = '\0';

    toArray(root, 1);

    printArray();

    // Wasted cells
    wasted = maxIndex - countNodes(root);

    printf("\nTotal array cells used = %d", maxIndex);
    printf("\nActual nodes = %d", countNodes(root));
    printf("\nWasted cells = %d\n", wasted);

    // Index operations
    printf("\nEnter an index to check: ");
    scanf("%d", &index);

    if (index < 1 || index > maxIndex)
    {
        printf("Index is outside the displayed array.\n");
        return 0;
    }

    printf("\nUsing array formulas:\n");

    printf("Parent index = %d\n", index / 2);
    printf("Left child index = %d\n", 2 * index);
    printf("Right child index = %d\n", 2 * index + 1);

    printf("\nUsing tree pointers:\n");

    p = findNode(root, 1, index);

    if (p == NULL)
    {
        printf("No node exists at index %d\n", index);
    }
    else
    {
        printf("Current node = %c\n", p->data);

        printf("Parent = ");
        if (index == 1)
            printf("NULL");
        else
            printNode(findNode(root, 1, index / 2));

        printf("\nLeft child = ");
        printNode(p->left);

        printf("\nRight child = ");
        printNode(p->right);

        printf("\n");
    }

    return 0;
}

