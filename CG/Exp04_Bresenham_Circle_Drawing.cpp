// Experiment 04: Implementation of Circle Drawing Using Bresenham's Circle Drawing Algorithm with C++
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
    p = 3 - 2 * r;
    printf("Initial decision parameter p0 = %d\n", p);

    while (x <= y)
    {
        plot8(cx, cy, x, y, LIGHTGREEN);
        n++;
        if (p < 0)
            p += 4 * x + 6;
        else
        {
            p += 4 * (x - y) + 10;
            y--;
        }
        x++;
    }

    printf("Points calculated in one octant = %d\n", n);
    printf("Last point of the octant = (%d, %d)\n", x - 1, y);

    setcolor(WHITE);
    outtextxy(10, 10, (char*)"Bresenham's Circle Drawing Algorithm");

    getch();
    closegraph();
    return 0;
}
