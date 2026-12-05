// Experiment 12: Implementation of Polygon Clipping Using the Sutherland-Hodgman Polygon Clipping Algorithm
#include <graphics.h>
#include <stdio.h>
#define OX 50
#define OY 450

float xmin, ymin, xmax, ymax;

void L(float x1, float y1, float x2, float y2)
{
    line(OX + x1, OY - y1, OX + x2, OY - y2);
}

int inside(float x, float y, int e)
{
    if (e == 0) return x >= xmin;
    if (e == 1) return x <= xmax;
    if (e == 2) return y >= ymin;
    return y <= ymax;
}

void intersect(float ax, float ay, float bx, float by, int e, float *x, float *y)
{
    if (e < 2)
    {
        *x = (e == 0) ? xmin : xmax;
        *y = ay + (by - ay) * (*x - ax) / (bx - ax);
    }
    else
    {
        *y = (e == 2) ? ymin : ymax;
        *x = ax + (bx - ax) * (*y - ay) / (by - ay);
    }
}

void drawPoly(float px[], float py[], int n)
{
    for (int i = 0; i < n; i++)
    {
        int j = (i + 1) % n;
        L(px[i], py[i], px[j], py[j]);
    }
}

int main()
{
    float vx[50], vy[50], wx[100], wy[100];
    int n, m, i, e;

    printf("Enter clipping window (xmin ymin xmax ymax): ");
    scanf("%f %f %f %f", &xmin, &ymin, &xmax, &ymax);
    printf("Enter number of polygon vertices: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++)
    {
        printf("Enter vertex %d (x y): ", i + 1);
        scanf("%f %f", &vx[i], &vy[i]);
    }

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
    drawPoly(vx, vy, n);

    for (e = 0; e < 4; e++)
    {
        m = 0;
        for (i = 0; i < n; i++)
        {
            int j = (i + 1) % n;
            float ix, iy;
            int a = inside(vx[i], vy[i], e);
            int b = inside(vx[j], vy[j], e);
            if (a && b)
            {
                wx[m] = vx[j]; wy[m] = vy[j]; m++;
            }
            else if (a && !b)
            {
                intersect(vx[i], vy[i], vx[j], vy[j], e, &ix, &iy);
                wx[m] = ix; wy[m] = iy; m++;
            }
            else if (!a && b)
            {
                intersect(vx[i], vy[i], vx[j], vy[j], e, &ix, &iy);
                wx[m] = ix; wy[m] = iy; m++;
                wx[m] = vx[j]; wy[m] = vy[j]; m++;
            }
        }
        n = m;
        for (i = 0; i < n; i++) { vx[i] = wx[i]; vy[i] = wy[i]; }

    }

    printf("\nClipped polygon vertices:\n");
    for (i = 0; i < n; i++)
        printf("  (%.2f, %.2f)\n", vx[i], vy[i]);

    setcolor(LIGHTGREEN);
    drawPoly(vx, vy, n);
    for (i = 0; i < n; i++)
    {
        int j = (i + 1) % n;
        L(vx[i] + 1, vy[i], vx[j] + 1, vy[j]);
        L(vx[i], vy[i] + 1, vx[j], vy[j] + 1);
    }

    setcolor(WHITE);
    outtextxy(10, 10, (char*)"Sutherland-Hodgman Polygon Clipping");
    outtextxy(10, 30, (char*)"White : Clipping window");
    setcolor(RED);
    outtextxy(10, 45, (char*)"Red   : Original polygon");
    setcolor(LIGHTGREEN);
    outtextxy(10, 60, (char*)"Green : Clipped polygon");

    getch();
    closegraph();
    return 0;
}
