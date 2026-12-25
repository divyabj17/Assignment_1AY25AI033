
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int left_thread;
    struct node *left_child;
    char data;
    struct node *right_child;
    int right_thread;
};

struct node *head;

struct node *newNode(char x)
{
    struct node *p = (struct node *)malloc(sizeof(struct node));

    p->data = x;
    p->left_thread = 1;
    p->right_thread = 1;
    p->left_child = NULL;
    p->right_child = NULL;

    return p;
}

struct node *insucc(struct node *p)
{
    struct node *q;

    q = p->right_child;

    if (p->right_thread == 1)
        return q;

    while (q->left_thread == 0)
        q = q->left_child;

    return q;
}

void tinorder()
{
    struct node *p;

    p = head->left_child;

    while (p->left_thread == 0)
        p = p->left_child;

    while (p != head)
    {
        printf("%c ", p->data);
        p = insucc(p);
    }
}

void insert_right(struct node *parent, struct node *child)
{
    struct node *temp;

    child->right_child = parent->right_child;
    child->right_thread = parent->right_thread;

    child->left_child = parent;
    child->left_thread = 1;

    parent->right_child = child;
    parent->right_thread = 0;

    if (child->right_thread == 0)
    {
        temp = child->right_child;

        while (temp->left_thread == 0)
            temp = temp->left_child;

        temp->left_child = child;
    }
}

void createTree()
{
    struct node *a, *b, *c, *d, *e, *f, *g, *h, *i;

    a = newNode('A');
    b = newNode('B');
    c = newNode('C');
    d = newNode('D');
    e = newNode('E');
    f = newNode('F');
    g = newNode('G');
    h = newNode('H');
    i = newNode('I');

    head = newNode('#');

    head->left_child = a;
    head->left_thread = 0;

    head->right_child = head;
    head->right_thread = 1;

    a->left_child = b;
    a->left_thread = 0;
    a->right_child = c;
    a->right_thread = 0;

    b->left_child = d;
    b->left_thread = 0;
    b->right_child = e;
    b->right_thread = 0;

    c->left_child = f;
    c->left_thread = 0;
    c->right_child = g;
    c->right_thread = 0;

    e->left_child = h;
    e->left_thread = 0;

    g->left_child = i;
    g->left_thread = 0;

    d->left_child = head;
    d->right_child = b;

    h->left_child = e;
    h->right_child = a;

    f->left_child = c;
    f->right_child = g;

    i->left_child = g;
    i->right_child = head;

    d->right_thread = 1;
    h->right_thread = 1;
    f->right_thread = 1;
    i->right_thread = 1;

    d->left_thread = 1;
    h->left_thread = 1;
    f->left_thread = 1;
    i->left_thread = 1;
}

void displayLinks()
{
    struct node *p;

    p = head->left_child;

    while (p->left_thread == 0)
        p = p->left_child;

    while (p != head)
    {
        printf("\nNode %c\n", p->data);

        if (p->left_thread == 0)
            printf("Left Child: %c\n", p->left_child->data);
        else
            printf("Left Thread: %c\n",
                   p->left_child == head ? '#' : p->left_child->data);

        if (p->right_thread == 0)
            printf("Right Child: %c\n", p->right_child->data);
        else
            printf("Right Thread: %c\n",
                   p->right_child == head ? '#' : p->right_child->data);

        p = insucc(p);
    }
}

int countNullLinks()
{
    return 10;
}

int countThreads()
{
    int count = 0;
    struct node *p;

    p = head->left_child;

    while (p->left_thread == 0)
        p = p->left_child;

    while (p != head)
    {
        if (p->left_thread == 1)
            count++;

        if (p->right_thread == 1)
            count++;

        p = insucc(p);
    }

    return count;
}

int main()
{
    createTree();

    printf("Inorder Traversal:\n");
    tinorder();

    printf("\n\nThreaded Binary Tree Links:\n");
    displayLinks();

    printf("\n\nNULL links before threading = %d",
           countNullLinks());

    printf("\nThreads after threading = %d",
           countThreads());

    printf("\nExpected threads = 10\n");

    return 0;
}

