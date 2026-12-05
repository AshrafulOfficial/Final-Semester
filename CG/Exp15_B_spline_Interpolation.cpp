// Experiment 15: Implementation of Spline Interpolation using B-spline Basis Functions
#include <graphics.h>
#include <stdio.h>
#define OX 50
#define OY 450

void L(float x1, float y1, float x2, float y2)
{
    line(OX + x1, OY - y1, OX + x2, OY - y2);
}

float basis(int k, float u)
{
    if (k == 0) return (1 - u) * (1 - u) * (1 - u) / 6;
    if (k == 1) return (3 * u * u * u - 6 * u * u + 4) / 6;
    if (k == 2) return (-3 * u * u * u + 3 * u * u + 3 * u + 1) / 6;
    return u * u * u / 6;
}

int main()
{
    int n, i, k;
    float x[30], y[30], u, px, py, qx, qy;

    printf("Enter number of control points (minimum 4): ");
    scanf("%d", &n);
    for (i = 0; i < n; i++)
    {
        printf("Enter control point %d (x y): ", i);
        scanf("%f %f", &x[i], &y[i]);
    }

    printf("\nB-spline basis functions at u = 0.5:\n");
    float sum = 0;
    for (k = 0; k < 4; k++)
    {
        printf("  B%d(0.5) = %.4f\n", k, basis(k, 0.5));
        sum += basis(k, 0.5);
    }
    printf("  Sum     = %.4f\n", sum);


    initwindow(600, 500);

    setcolor(DARKGRAY);
    L(0, 0, 520, 0);
    L(0, 0, 0, 420);

    setcolor(LIGHTGRAY);
    for (i = 0; i < n - 1; i++)
        L(x[i], y[i], x[i + 1], y[i + 1]);
    for (i = 0; i < n; i++)
        circle(OX + x[i], OY - y[i], 4);

    setcolor(LIGHTGREEN);
    for (i = 0; i <= n - 4; i++)
    {
        px = 0; py = 0;
        for (k = 0; k < 4; k++)
        {
            px += x[i + k] * basis(k, 0);
            py += y[i + k] * basis(k, 0);
        }
        qx = px; qy = py;
        for (u = 0.02; u <= 1.0001; u += 0.02)
        {
            px = 0; py = 0;
            for (k = 0; k < 4; k++)
            {
                px += x[i + k] * basis(k, u);
                py += y[i + k] * basis(k, u);
            }
            L(qx, qy, px, py);
            L(qx + 1, qy, px + 1, py);
            qx = px; qy = py;
        }
        setcolor(YELLOW);
        circle(OX + qx, OY - qy, 3);
        setcolor(LIGHTGREEN);
    }

    setcolor(WHITE);
    outtextxy(10, 10, (char*)"Spline Interpolation Using B-spline Basis Functions");
    setcolor(LIGHTGRAY);
    outtextxy(10, 30, (char*)"Gray   : Control polygon");
    setcolor(LIGHTGREEN);
    outtextxy(10, 45, (char*)"Green  : Cubic B-spline curve");
    setcolor(YELLOW);
    outtextxy(10, 60, (char*)"Yellow : Segment end points");

    getch();
    closegraph();
    return 0;
}
