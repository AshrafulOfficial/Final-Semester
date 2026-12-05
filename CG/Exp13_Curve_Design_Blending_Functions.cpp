// Experiment 13: Implementation of Curve Design Using Blending Functions
#include <graphics.h>
#include <stdio.h>
#include <math.h>
#define OX 50
#define OY 450

void L(float x1, float y1, float x2, float y2)
{
    line(OX + x1, OY - y1, OX + x2, OY - y2);
}

float C(int n, int k)
{
    float r = 1;
    for (int i = 1; i <= k; i++)
        r = r * (n - k + i) / i;
    return r;
}

float B(int n, int i, float u)
{
    return C(n, i) * pow(u, i) * pow(1 - u, n - i);
}

int main()
{
    int n, i, m;
    float x[20], y[20], u, px, py, qx, qy;
    int col[8] = {LIGHTRED, YELLOW, LIGHTGREEN, LIGHTCYAN, LIGHTMAGENTA, LIGHTBLUE, WHITE, BROWN};

    printf("Enter number of control points: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++)
    {
        printf("Enter control point %d (x y): ", i);
        scanf("%f %f", &x[i], &y[i]);
    }
    m = n - 1;

    printf("\nBlending functions at u = 0.5:\n");
    float sum = 0;
    for (i = 0; i <= m; i++)
    {
        printf("  B(%d,%d) = %.4f\n", i, m, B(m, i, 0.5));
        sum += B(m, i, 0.5);
    }
    printf("  Sum  = %.4f\n", sum);


    initwindow(900, 500);

    setcolor(DARKGRAY);
    L(0, 0, 520, 0);
    L(0, 0, 0, 420);

    setcolor(LIGHTGRAY);
    for (i = 0; i < m; i++)
        L(x[i], y[i], x[i + 1], y[i + 1]);
    for (i = 0; i <= m; i++)
        circle(OX + x[i], OY - y[i], 4);

    setcolor(LIGHTGREEN);
    qx = x[0]; qy = y[0];
    for (u = 0.005; u <= 1.0001; u += 0.005)
    {
        px = 0; py = 0;
        for (i = 0; i <= m; i++)
        {
            px += x[i] * B(m, i, u);
            py += y[i] * B(m, i, u);
        }
        L(qx, qy, px, py);
        L(qx + 1, qy, px + 1, py);
        qx = px; qy = py;
    }

    setcolor(DARKGRAY);
    line(620, 450, 880, 450);
    line(620, 450, 620, 240);
    for (i = 0; i <= m; i++)
    {
        setcolor(col[i % 8]);
        float pu = 0, pv = B(m, i, 0);
        for (u = 0.01; u <= 1.0001; u += 0.01)
        {
            float v = B(m, i, u);
            line(620 + pu * 250, 450 - pv * 200, 620 + u * 250, 450 - v * 200);
            pu = u; pv = v;
        }
    }

    setcolor(WHITE);
    outtextxy(10, 10, (char*)"Curve Design Using Blending Functions (Bezier)");
    setcolor(LIGHTGRAY);
    outtextxy(10, 30, (char*)"Gray  : Control polygon");
    setcolor(LIGHTGREEN);
    outtextxy(10, 45, (char*)"Green : Bezier curve");
    setcolor(WHITE);
    outtextxy(620, 220, (char*)"Blending functions B(i,n)");

    getch();
    closegraph();
    return 0;
}
