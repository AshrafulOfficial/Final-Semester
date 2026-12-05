// Experiment 07: Implementation of Coordinate Transformations Using Translation, Rotation, and Scaling
#include <graphics.h>
#include <stdio.h>
#include <math.h>
#define OX 50
#define OY 450
#define PI 3.14159265

void L(float x1, float y1, float x2, float y2)
{
    line(OX + x1, OY - y1, OX + x2, OY - y2);
}

void draw(float x[], float y[], int n, int c)
{
    setcolor(c);
    for (int i = 0; i < n; i++)
    {
        int j = (i + 1) % n;
        L(x[i], y[i], x[j], y[j]);
    }
}

void show(const char *s, float x[], float y[], int n)
{
    printf("%s:\n", s);
    for (int i = 0; i < n; i++)
        printf("  (%.2f, %.2f)\n", x[i], y[i]);
}

int main()
{
    int n, i;
    float x[10], y[10], h, k, ang, sx, sy, a;
    float x1[10], y1[10], x2[10], y2[10], x3[10], y3[10];

    printf("Enter number of vertices: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++)
    {
        printf("Enter vertex %d (x y): ", i + 1);
        scanf("%f %f", &x[i], &y[i]);
    }
    printf("Enter new origin (h k): ");
    scanf("%f %f", &h, &k);
    printf("Enter axes rotation angle (degrees): ");
    scanf("%f", &ang);
    printf("Enter axes scale factors (sx sy): ");
    scanf("%f %f", &sx, &sy);

    a = ang * PI / 180;
    for (i = 0; i < n; i++)
    {
        x1[i] = x[i] - h;
        y1[i] = y[i] - k;
        x2[i] = x[i] * cos(a) + y[i] * sin(a);
        y2[i] = -x[i] * sin(a) + y[i] * cos(a);
        x3[i] = x[i] / sx;
        y3[i] = y[i] / sy;
    }

    printf("\n");
    show("Coordinates after translation of axes", x1, y1, n);
    show("Coordinates after rotation of axes", x2, y2, n);
    show("Coordinates after scaling of axes", x3, y3, n);

    initwindow(600, 500);

    setcolor(DARKGRAY);
    L(0, 0, 520, 0);
    L(0, 0, 0, 420);

    draw(x, y, n, WHITE);
    draw(x1, y1, n, LIGHTGREEN);
    draw(x2, y2, n, YELLOW);
    draw(x3, y3, n, LIGHTCYAN);

    setcolor(WHITE);
    outtextxy(10, 10, (char*)"Coordinate Transformations");
    outtextxy(10, 30, (char*)"White  : Coordinates in old system");
    setcolor(LIGHTGREEN);
    outtextxy(10, 45, (char*)"Green  : Axes translated");
    setcolor(YELLOW);
    outtextxy(10, 60, (char*)"Yellow : Axes rotated");
    setcolor(LIGHTCYAN);
    outtextxy(10, 75, (char*)"Cyan   : Axes scaled");

    getch();
    closegraph();
    return 0;
}
