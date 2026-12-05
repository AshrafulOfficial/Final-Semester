// Experiment 08: Implementation of Shearing Transformation Along X-axis, Y-axis, and Combined X-Y Axes
#include <graphics.h>
#include <stdio.h>
#define OX 50
#define OY 450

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
    float x[10], y[10], shx, shy;
    float x1[10], y1[10], x2[10], y2[10], x3[10], y3[10];

    printf("Enter number of vertices: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++)
    {
        printf("Enter vertex %d (x y): ", i + 1);
        scanf("%f %f", &x[i], &y[i]);
    }
    printf("Enter shear factors (shx shy): ");
    scanf("%f %f", &shx, &shy);

    for (i = 0; i < n; i++)
    {
        x1[i] = x[i] + shx * y[i];
        y1[i] = y[i];
        x2[i] = x[i];
        y2[i] = y[i] + shy * x[i];
        x3[i] = x[i] + shx * y[i];
        y3[i] = y[i] + shy * x[i];
    }

    printf("\n");
    show("After x-shear", x1, y1, n);
    show("After y-shear", x2, y2, n);
    show("After xy-shear", x3, y3, n);

    initwindow(600, 500);

    setcolor(DARKGRAY);
    L(0, 0, 520, 0);
    L(0, 0, 0, 420);

    draw(x, y, n, WHITE);
    draw(x1, y1, n, LIGHTGREEN);
    draw(x2, y2, n, YELLOW);
    draw(x3, y3, n, LIGHTCYAN);

    setcolor(WHITE);
    outtextxy(10, 10, (char*)"Shearing Transformation");
    outtextxy(10, 30, (char*)"White  : Original");
    setcolor(LIGHTGREEN);
    outtextxy(10, 45, (char*)"Green  : X-shear");
    setcolor(YELLOW);
    outtextxy(10, 60, (char*)"Yellow : Y-shear");
    setcolor(LIGHTCYAN);
    outtextxy(10, 75, (char*)"Cyan   : XY-shear");

    getch();
    closegraph();
    return 0;
}
