// Experiment 10: Implementation of Line Clipping Using the Liang-Barsky Line Clipping Algorithm
#include <graphics.h>
#include <stdio.h>
#define OX 50
#define OY 450

void L(float x1, float y1, float x2, float y2)
{
    line(OX + x1, OY - y1, OX + x2, OY - y2);
}

int main()
{
    float xmin, ymin, xmax, ymax, x1, y1, x2, y2, dx, dy;
    float p[4], q[4], r, t1 = 0, t2 = 1;
    int i, accept = 1;

    printf("Enter clipping window (xmin ymin xmax ymax): ");
    scanf("%f %f %f %f", &xmin, &ymin, &xmax, &ymax);
    printf("Enter line end points (x1 y1 x2 y2): ");
    scanf("%f %f %f %f", &x1, &y1, &x2, &y2);

    dx = x2 - x1;
    dy = y2 - y1;
    p[0] = -dx; q[0] = x1 - xmin;
    p[1] = dx;  q[1] = xmax - x1;
    p[2] = -dy; q[2] = y1 - ymin;
    p[3] = dy;  q[3] = ymax - y1;

    for (i = 0; i < 4 && accept; i++)
    {
        if (p[i] == 0)
        {
            if (q[i] < 0) accept = 0;
        }
        else
        {
            r = q[i] / p[i];
            if (p[i] < 0)
            {
                if (r > t1) t1 = r;
            }
            else
            {
                if (r < t2) t2 = r;
            }
            if (t1 > t2) accept = 0;
        }
    }

    printf("\nt1 = %.3f, t2 = %.3f\n", t1, t2);

    float cx1 = x1 + t1 * dx, cy1 = y1 + t1 * dy;
    float cx2 = x1 + t2 * dx, cy2 = y1 + t2 * dy;

    if (accept)
        printf("Line accepted. Clipped line: (%.2f,%.2f) to (%.2f,%.2f)\n", cx1, cy1, cx2, cy2);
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
    L(x1, y1, x2, y2);

    if (accept)
    {
        setcolor(LIGHTGREEN);
        L(cx1, cy1, cx2, cy2);
        L(cx1 + 1, cy1, cx2 + 1, cy2);
        L(cx1, cy1 + 1, cx2, cy2 + 1);
    }

    setcolor(WHITE);
    outtextxy(10, 10, (char*)"Liang-Barsky Line Clipping");
    outtextxy(10, 30, (char*)"White : Clipping window");
    setcolor(RED);
    outtextxy(10, 45, (char*)"Red   : Original line");
    setcolor(LIGHTGREEN);
    outtextxy(10, 60, (char*)"Green : Clipped line");

    getch();
    closegraph();
    return 0;
}
