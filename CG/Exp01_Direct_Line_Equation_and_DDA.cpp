// Experiment 01: Implementation of Line Drawing Using Direct Line Equation and DDA Algorithm with C++
#include <graphics.h>
#include <stdio.h>
#include <math.h>
#define OX 50
#define OY 450

void P(int x, int y, int c)
{
    putpixel(OX + x, OY - y, c);
}

int main()
{
    int x1, y1, x2, y2, x, y, k, steps, n1 = 0, n2 = 0;
    float m, b, dx, dy, xinc, yinc, fx, fy;

    printf("Enter end points (x1 y1 x2 y2): ");
    scanf("%d %d %d %d", &x1, &y1, &x2, &y2);

    initwindow(600, 500);

    setcolor(DARKGRAY);
    line(OX, OY, OX + 520, OY);
    line(OX, OY, OX, OY - 420);

    if (x1 > x2)
    {
        x = x1; x1 = x2; x2 = x;
        y = y1; y1 = y2; y2 = y;
    }

    if (x1 == x2)
    {
        for (y = y1; y <= y2; y++) { P(x1, y, RED); n1++; }
    }
    else
    {
        m = (float)(y2 - y1) / (x2 - x1);
        b = y1 - m * x1;
        if (fabs(m) <= 1)
        {
            for (x = x1; x <= x2; x++)
            {
                y = (int)(m * x + b + 0.5);
                P(x, y, RED);
                n1++;
            }
        }
        else
        {
            int ys = y1 < y2 ? 1 : -1;
            for (y = y1; y != y2 + ys; y += ys)
            {
                x = (int)((y - b) / m + 0.5);
                P(x, y, RED);
                n1++;
            }
        }
        printf("Slope m = %.3f, intercept b = %.3f\n", m, b);
    }

    dx = x2 - x1;
    dy = y2 - y1;
    steps = fabs(dx) > fabs(dy) ? fabs(dx) : fabs(dy);
    xinc = dx / steps;
    yinc = dy / steps;
    fx = x1;
    fy = y1;
    for (k = 0; k <= steps; k++)
    {
        P((int)(fx + 0.5), (int)(fy + 0.5) + 10, LIGHTGREEN);
        fx += xinc;
        fy += yinc;
        n2++;
    }

    printf("Direct equation: %d points plotted\n", n1);
    printf("DDA: steps = %d, xinc = %.3f, yinc = %.3f, %d points plotted\n", steps, xinc, yinc, n2);

    setcolor(WHITE);
    outtextxy(10, 10, (char*)"Line Drawing: Direct Equation and DDA");
    setcolor(RED);
    outtextxy(10, 30, (char*)"Red   : Direct line equation");
    setcolor(LIGHTGREEN);
    outtextxy(10, 45, (char*)"Green : DDA (shifted up by 10 pixels)");

    getch();
    closegraph();
    return 0;
}
