// Experiment 09: Implementation of Line Clipping Using the Cohen-Sutherland Line Clipping Algorithm
#include <graphics.h>
#include <stdio.h>
#define OX 50
#define OY 450
#define LEFT 1
#define RIGHT 2
#define BOTTOM 4
#define TOP 8

float xmin, ymin, xmax, ymax;

void L(float x1, float y1, float x2, float y2)
{
    line(OX + x1, OY - y1, OX + x2, OY - y2);
}

int regionCode(float x, float y)
{
    int c = 0;
    if (x < xmin) c |= LEFT;
    if (x > xmax) c |= RIGHT;
    if (y < ymin) c |= BOTTOM;
    if (y > ymax) c |= TOP;
    return c;
}

int main()
{
    float x1, y1, x2, y2, ox1, oy1, ox2, oy2, x, y;
    int c1, c2, co, done = 0, accept = 0;

    printf("Enter clipping window (xmin ymin xmax ymax): ");
    scanf("%f %f %f %f", &xmin, &ymin, &xmax, &ymax);
    printf("Enter line end points (x1 y1 x2 y2): ");
    scanf("%f %f %f %f", &x1, &y1, &x2, &y2);
    ox1 = x1; oy1 = y1; ox2 = x2; oy2 = y2;

    while (!done)
    {
        c1 = regionCode(x1, y1);
        c2 = regionCode(x2, y2);
        if ((c1 | c2) == 0)
        {
            accept = 1;
            done = 1;
        }
        else if (c1 & c2)
        {
            done = 1;
        }
        else
        {
            co = c1 ? c1 : c2;
            if (co & TOP)
            {
                x = x1 + (x2 - x1) * (ymax - y1) / (y2 - y1);
                y = ymax;
            }
            else if (co & BOTTOM)
            {
                x = x1 + (x2 - x1) * (ymin - y1) / (y2 - y1);
                y = ymin;
            }
            else if (co & RIGHT)
            {
                y = y1 + (y2 - y1) * (xmax - x1) / (x2 - x1);
                x = xmax;
            }
            else
            {
                y = y1 + (y2 - y1) * (xmin - x1) / (x2 - x1);
                x = xmin;
            }
            if (co == c1) { x1 = x; y1 = y; }
            else { x2 = x; y2 = y; }
        }
    }

    if (accept)
        printf("Line accepted. Clipped line: (%.2f,%.2f) to (%.2f,%.2f)\n", x1, y1, x2, y2);
    else
        printf("Line rejected (completely outside the window).\n");

    initwindow(600, 500);

    setcolor(DARKGRAY);
    L(0, 0, 520, 0);
    L(0, 0, 0, 420);

    setcolor(WHITE);
    L(xmin, ymin, xmax, ymin);
    L(xmax, ymin, xmax, ymax);
    L(xmax, ymax, xmin, ymax);
    L(xmin, ymax, xmin, ymin);

    setcolor(RED);
    L(ox1, oy1, ox2, oy2);

    if (accept)
    {
        setcolor(LIGHTGREEN);
        L(x1, y1, x2, y2);
        L(x1 + 1, y1, x2 + 1, y2);
        L(x1, y1 + 1, x2, y2 + 1);
    }

    setcolor(WHITE);
    outtextxy(10, 10, (char*)"Cohen-Sutherland Line Clipping");
    setcolor(WHITE);
    outtextxy(10, 30, (char*)"White : Clipping window");
    setcolor(RED);
    outtextxy(10, 45, (char*)"Red   : Original line");
    setcolor(LIGHTGREEN);
    outtextxy(10, 60, (char*)"Green : Clipped line");

    getch();
    closegraph();
    return 0;
}
