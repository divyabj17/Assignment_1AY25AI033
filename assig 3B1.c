
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100


struct node
{
    char data;
    struct node *left, *right;
};


struct node *queue[MAX];
int front = 0, rear = -1;

void enqueue(struct node *p)
{
    queue[++rear] = p;
}


struct node *dequeue()
{
    return queue[front++];
}


struct node *newNode(char x)
{
    struct node *p = (struct node *)malloc(sizeof(struct node));
    p->data = x;
    p->left = p->right = NULL;
    return p;
}


struct node *buildTree()
{
    char x[20];
    struct node *root, *p;

    printf("Enter root value (# for empty): ");
    scanf("%s", x);

    if (strcmp(x, "#") == 0)
        return NULL;

    root = newNode(x[0]);

    front = 0;
    rear = -1;
    enqueue(root);

    while (front <= rear)
    {
        p = dequeue();

        printf("Enter left and right child of %c: ", p->data);

        scanf("%s", x);
        if (strcmp(x, "#") != 0)
        {
            p->left = newNode(x[0]);
            enqueue(p->left);
        }

        scanf("%s", x);
        if (strcmp(x, "#") != 0)
        {
            p->right = newNode(x[0]);
            enqueue(p->right);
        }
    }

    return root;
}

 
void preorder(struct node *root)
{
    if (root != NULL)
    {
        printf("%c ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void inorder(struct node *root)
{
    if (root != NULL)
    {
        inorder(root->left);
        printf("%c ", root->data);
        inorder(root->right);
    }
}
void postorder(struct node *root)
{
    if (root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        printf("%c ", root->data);
    }
}


void iterativeInorder(struct node *root)
{
    struct node *stack[MAX];
    int top = -1;
    struct node *p = root;

    while (p != NULL || top != -1)
    {
        while (p != NULL)
        {
            stack[++top] = p;
            p = p->left;
        }

        p = stack[top--];
        printf("%c ", p->data);

        p = p->right;
    }
}

void level_order(struct node *root)
{
    struct node *p;

    if (root == NULL)
        return;

    front = 0;
    rear = -1;
    enqueue(root);

    while (front <= rear)
    {
        p = dequeue();
        printf("%c ", p->data);

        if (p->left != NULL)
            enqueue(p->left);

        if (p->right != NULL)
            enqueue(p->right);
    }
}


int countNodes(struct node *root)
{
    if (root == NULL)
        return 0;

    return 1 + countNodes(root->left)
             + countNodes(root->right);
}

// Count leaf nodes
int countLeaves(struct node *root)
{
    if (root == NULL)
        return 0;

    if (root->left == NULL && root->right == NULL)
        return 1;

    return countLeaves(root->left)
         + countLeaves(root->right);
}


int countDegree2(struct node *root)
{
    if (root == NULL)
        return 0;

    int count = 0;

    if (root->left != NULL && root->right != NULL)
        count = 1;

    return count + countDegree2(root->left)
                 + countDegree2(root->right);
}


int height(struct node *root)
{
    if (root == NULL)
        return 0;

    int lh = height(root->left);
    int rh = height(root->right);

    return 1 + (lh > rh ? lh : rh);
}


int isFull(struct node *root)
{
    if (root == NULL)
        return 1;

    if (root->left == NULL && root->right == NULL)
        return 1;

    if (root->left != NULL && root->right != NULL)
        return isFull(root->left) && isFull(root->right);

    return 0;
}


int main()
{
    struct node *root;

    int n, leaves, degree2, h;
    int maxNodes;

    root = buildTree();

    printf("\nPreorder: ");
    preorder(root);

    printf("\nInorder: ");
    inorder(root);

    printf("\nPostorder: ");
    postorder(root);

    printf("\nIterative Inorder: ");
    iterativeInorder(root);

    printf("\nLevel Order: ");
    level_order(root);

    n = countNodes(root);
    leaves = countLeaves(root);
    degree2 = countDegree2(root);
    h = height(root);

    printf("\n\nTotal Nodes = %d", n);
    printf("\nLeaf Nodes (n0) = %d", leaves);
    printf("\nDegree 2 Nodes (n2) = %d", degree2);
    printf("\nHeight = %d", h);

    printf("\nCheck n0 = n2 + 1: ");

    if (leaves == degree2 + 1)
        printf("Satisfied");
    else
        printf("Not Satisfied");

    if (h == 0)
        maxNodes = 0;
    else
        maxNodes = (1 << h) - 1;

    printf("\nMaximum possible nodes (2^k - 1) = %d",
           maxNodes);

    printf("\nTree is Full: ");

    if (isFull(root))
        printf("Yes");
    else
        printf("No");

    return 0;
}

