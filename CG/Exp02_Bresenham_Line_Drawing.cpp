// Experiment 02: Implementation of Line Drawing Using Bresenham's Line Drawing Algorithm with C++
#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#define OX 50
#define OY 450

void P(int x, int y, int c)
{
    putpixel(OX + x, OY - y, c);
}

int main()
{
    int x1, y1, x2, y2, dx, dy, sx, sy, x, y, p, i, n = 0;

    printf("Enter end points (x1 y1 x2 y2): ");
    scanf("%d %d %d %d", &x1, &y1, &x2, &y2);

    initwindow(600, 500);

    setcolor(DARKGRAY);
    line(OX, OY, OX + 520, OY);
    line(OX, OY, OX, OY - 420);

    dx = abs(x2 - x1);
    dy = abs(y2 - y1);
    sx = x1 < x2 ? 1 : -1;
    sy = y1 < y2 ? 1 : -1;
    x = x1;
    y = y1;
    P(x, y, LIGHTGREEN);
    n = 1;

    if (dx >= dy)
    {
        p = 2 * dy - dx;
        printf("Initial decision parameter p0 = %d\n", p);
        for (i = 0; i < dx; i++)
        {
            x += sx;
            if (p < 0)
                p += 2 * dy;
            else
            {
                y += sy;
                p += 2 * dy - 2 * dx;
            }
            P(x, y, LIGHTGREEN);
            n++;
        }
    }
    else
    {
        p = 2 * dx - dy;
        printf("Initial decision parameter p0 = %d\n", p);
        for (i = 0; i < dy; i++)
        {
            y += sy;
            if (p < 0)
                p += 2 * dx;
            else
            {
                x += sx;
                p += 2 * dx - 2 * dy;
            }
            P(x, y, LIGHTGREEN);
            n++;
        }
    }

    printf("Last point plotted = (%d, %d)\n", x, y);
    printf("Total points plotted = %d\n", n);

    setcolor(WHITE);
    outtextxy(10, 10, (char*)"Bresenham's Line Drawing Algorithm");

    getch();
    closegraph();
    return 0;
}
