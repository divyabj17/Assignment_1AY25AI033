
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left, *right;
};

struct node *newNode(int x)
{
    struct node *p = (struct node *)malloc(sizeof(struct node));
    p->data = x;
    p->left = p->right = NULL;
    return p;
}

struct node *modified_search(struct node *root, int x)
{
    struct node *parent = NULL;

    while (root != NULL && root->data != x)
    {
        parent = root;

        if (x < root->data)
            root = root->left;
        else
            root = root->right;
    }

    return parent;
}

struct node *insert(struct node *root, int x)
{
    struct node *parent, *p;

    if (root == NULL)
        return newNode(x);

    parent = modified_search(root, x);

    if (parent == NULL || parent->data == x)
    {
        printf("Duplicate key: %d\n", x);
        return root;
    }

    p = newNode(x);

    if (x < parent->data)
        parent->left = p;
    else
        parent->right = p;

    return root;
}

struct node *recursiveSearch(struct node *root, int x)
{
    if (root == NULL || root->data == x)
        return root;

    if (x < root->data)
        return recursiveSearch(root->left, x);

    return recursiveSearch(root->right, x);
}

struct node *iterativeSearch(struct node *root, int x)
{
    while (root != NULL)
    {
        if (root->data == x)
            return root;

        if (x < root->data)
            root = root->left;
        else
            root = root->right;
    }

    return NULL;
}

struct node *minimum(struct node *root)
{
    if (root == NULL)
        return NULL;

    while (root->left != NULL)
        root = root->left;

    return root;
}

struct node *maximum(struct node *root)
{
    if (root == NULL)
        return NULL;

    while (root->right != NULL)
        root = root->right;

    return root;
}

struct node *deleteNode(struct node *root, int x)
{
    struct node *temp;

    if (root == NULL)
        return NULL;

    if (x < root->data)
        root->left = deleteNode(root->left, x);

    else if (x > root->data)
        root->right = deleteNode(root->right, x);

    else
    {
        if (root->left == NULL && root->right == NULL)
        {
            printf("Leaf node deleted: %d\n", x);
            free(root);
            return NULL;
        }

        else if (root->left == NULL || root->right == NULL)
        {
            printf("One child node deleted: %d\n", x);

            temp = (root->left != NULL) ?
                   root->left : root->right;

            free(root);
            return temp;
        }

        else
        {
            printf("Two children node deleted: %d\n", x);

            temp = maximum(root->left);
            root->data = temp->data;
            root->left = deleteNode(root->left, temp->data);
        }
    }

    return root;
}

void inorder(struct node *root)
{
    if (root != NULL)
    {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

int countNodes(struct node *root)
{
    if (root == NULL)
        return 0;

    return 1 + countNodes(root->left)
             + countNodes(root->right);
}

int height(struct node *root)
{
    if (root == NULL)
        return 0;

    int lh = height(root->left);
    int rh = height(root->right);

    return 1 + (lh > rh ? lh : rh);
}

void displayTree(struct node *root, int space)
{
    int i;

    if (root == NULL)
        return;

    space += 5;

    displayTree(root->right, space);

    printf("\n");

    for (i = 5; i < space; i++)
        printf(" ");

    printf("%d\n", root->data);

    displayTree(root->left, space);
}
int main()
{
    struct node *root = NULL;
    struct node *p;

    int a[] = {50, 30, 70, 20, 40, 60, 80, 35, 45};
    int b[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int c[] = {5, 3, 8, 2, 4, 7, 9, 1, 6, 10};

    int i;

    printf("FIRST TEST\n");

    for (i = 0; i < 9; i++)
        root = insert(root, a[i]);

    printf("Inorder: ");
    inorder(root);

    p = recursiveSearch(root, 40);
    printf("\nRecursive Search 40: %s",
           p ? "Found" : "Not Found");

    p = iterativeSearch(root, 60);
    printf("\nIterative Search 60: %s\n",
           p ? "Found" : "Not Found");

    printf("\nAfter deleting 20:\n");
    root = deleteNode(root, 20);
    inorder(root);
    printf("\n");
    displayTree(root, 0);

    printf("\nAfter deleting 30:\n");
    root = deleteNode(root, 30);
    inorder(root);
    printf("\n");
    displayTree(root, 0);

    printf("\nAfter deleting 50:\n");
    root = deleteNode(root, 50);
    inorder(root);
    printf("\n");
    displayTree(root, 0);

    printf("\nMinimum = %d", minimum(root)->data);
    printf("\nMaximum = %d", maximum(root)->data);
    printf("\nNode Count = %d", countNodes(root));
    printf("\nHeight = %d\n", height(root));

    root = NULL;

    printf("\nSECOND TEST\n");

    for (i = 0; i < 10; i++)
        root = insert(root, b[i]);

    printf("Height of ascending insertion = %d\n", height(root));

    root = NULL;

    printf("\nTHIRD TEST\n");

    for (i = 0; i < 10; i++)
        root = insert(root, c[i]);

    printf("Height of balanced insertion = %d\n", height(root));

    return 0;
}

