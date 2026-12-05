// Experiment 05: Implementation of Circle Drawing Using Midpoint Circle Drawing Algorithm with C++
#include <graphics.h>
#include <stdio.h>
#define OX 50
#define OY 450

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
    int cx, cy, r, x, y, p, n = 0;

    printf("Enter radius: ");
    scanf("%d", &r);
    printf("Enter centre (x y): ");
    scanf("%d %d", &cx, &cy);

    initwindow(600, 500);

    x = 0;
    y = r;
    p = 1 - r;
    printf("Initial decision parameter p0 = %d\n", p);

    while (x <= y)
    {
        plot8(cx, cy, x, y, LIGHTCYAN);
        n++;
        x++;
        if (p < 0)
            p += 2 * x + 1;
        else
        {
            y--;
            p += 2 * (x - y) + 1;
        }
    }

    printf("Points calculated in one octant = %d\n", n);
    printf("Last point of the octant = (%d, %d)\n", x - 1, y);

    setcolor(WHITE);
    outtextxy(10, 10, (char*)"Midpoint Circle Drawing Algorithm");

    getch();
    closegraph();
    return 0;
}
