
#include <stdio.h>

typedef struct {
    int degree;
    float coef[101];
} polynomial;

polynomial add(polynomial a, polynomial b) {
    polynomial c;
    int i;

    c.degree = (a.degree > b.degree) ? a.degree : b.degree;

    for (i = 0; i <= c.degree; i++) {
        int exp = c.degree - i;
        float x = 0, y = 0;

        if (exp <= a.degree)
            x = a.coef[a.degree - exp];

        if (exp <= b.degree)
            y = b.coef[b.degree - exp];

        c.coef[i] = x + y;
    }

    return c;
}

void display(polynomial p) {
    int i, exp, printed = 0;
    float c;

    for (i = 0; i <= p.degree; i++) {
        c = p.coef[i];
        exp = p.degree - i;

        if (c == 0)
            continue;

        if (printed && c > 0)
            printf(" + ");
        else if (printed && c < 0)
            printf(" - ");
        else if (c < 0)
            printf("-");

        if (c < 0)
            c = -c;

        if (exp == 0 || c != 1)
            printf("%g", c);

        if (exp > 0) {
            printf("x");
            if (exp > 1)
                printf("^%d", exp);
        }

        printed = 1;
    }

    if (!printed)
        printf("0");

    printf("\n");
}

void readPoly(polynomial *p) {
    int i;

    printf("Enter degree: ");
    scanf("%d", &p->degree);

    if (p->degree < 0 || p->degree > 100) {
        printf("Invalid degree\n");
        p->degree = -1;
        return;
    }

    printf("Enter coefficients from highest to lowest exponent:\n");

    for (i = 0; i <= p->degree; i++)
        scanf("%f", &p->coef[i]);
}

int main() {
    polynomial a, b, c;

    printf("First polynomial:\n");
    readPoly(&a);
    if (a.degree < 0)
        return 1;

    printf("Second polynomial:\n");
    readPoly(&b);
    if (b.degree < 0)
        return 1;

    c = add(a, b);

    printf("A(x) = ");
    display(a);

    printf("B(x) = ");
    display(b);

    printf("Sum = ");
    display(c);

    return 0;
}

