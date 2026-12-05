// Experiment 03: Implementation of Circle Drawing Using Symmetric Point, Second-Order Polynomial, and Trigonometric Methods with C++
#include <graphics.h>
#include <stdio.h>
#include <math.h>
#define OX 50
#define OY 450

int cx, cy, r;

void P(int x, int y, int c)
{
    putpixel(OX + x, OY - y, c);
}

void plot8(int xc, int yc, int x, int y, int c)
{
    P(xc + x, yc + y, c);
    P(xc - x, yc + y, c);
    P(xc + x, yc - y, c);
    P(xc - x, yc - y, c);
    P(xc + y, yc + x, c);
    P(xc - y, yc + x, c);
    P(xc + y, yc - x, c);
    P(xc - y, yc - x, c);
}

int main()
{
    int x, y, n1 = 0, n2 = 0, n3 = 0, gap;
    float t;

    printf("Enter radius: ");
    scanf("%d", &r);
    printf("Enter centre (x y): ");
    scanf("%d %d", &cx, &cy);

    initwindow(600, 500);
    gap = 2 * r + 30;

    for (x = 0; x <= r / 1.4142; x++)
    {
        y = (int)(sqrt((float)(r * r - x * x)) + 0.5);
        plot8(cx, cy, x, y, RED);
        n1++;
    }

    for (x = -r; x <= r; x++)
    {
        y = (int)(sqrt((float)(r * r - x * x)) + 0.5);
        P(cx + gap + x, cy + y, LIGHTGREEN);
        P(cx + gap + x, cy - y, LIGHTGREEN);
        n2++;
    }

    for (t = 0; t < 6.2832; t += 0.5 / r)
    {
        x = (int)(r * cos(t) + 0.5);
        y = (int)(r * sin(t) + 0.5);
        P(cx + 2 * gap + x, cy + y, YELLOW);
        n3++;
    }

    printf("Symmetric point method     : %d points calculated\n", n1);
    printf("Second-order polynomial    : %d points calculated\n", n2);
    printf("Trigonometric method       : %d points calculated\n", n3);

    setcolor(WHITE);
    outtextxy(10, 10, (char*)"Circle Drawing Methods");
    setcolor(RED);
    outtextxy(10, 30, (char*)"Red    : Symmetric point (8-way)");
    setcolor(LIGHTGREEN);
    outtextxy(10, 45, (char*)"Green  : Second-order polynomial");
    setcolor(YELLOW);
    outtextxy(10, 60, (char*)"Yellow : Trigonometric");

    getch();
    closegraph();
    return 0;
}
