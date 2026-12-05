// Experiment 16: Implementation of Z buffer Algorithm
#include <graphics.h>
#include <stdio.h>
#include <math.h>
#define N 256

struct Tri
{
    float x[3], y[3], z[3];
    float A, B, C, D;
    int color;
};

Tri t[10];
float zbuf[N][N];
int fbuf[N][N];

float edge(float ax, float ay, float bx, float by, float x, float y)
{
    return (x - ax) * (by - ay) - (y - ay) * (bx - ax);
}

int inside(Tri *p, float x, float y)
{
    float e0 = edge(p->x[0], p->y[0], p->x[1], p->y[1], x, y);
    float e1 = edge(p->x[1], p->y[1], p->x[2], p->y[2], x, y);
    float e2 = edge(p->x[2], p->y[2], p->x[0], p->y[0], x, y);
    return (e0 >= -0.0001 && e1 >= -0.0001 && e2 >= -0.0001) || (e0 <= 0.0001 && e1 <= 0.0001 && e2 <= 0.0001);
}

int main()
{
    int n, i, j, k, x, y;
    int visible[10] = {0};

    printf("Enter number of triangles: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++)
    {
        printf("Enter triangle %d vertices (x1 y1 z1 x2 y2 z2 x3 y3 z3): ", i + 1);
        for (j = 0; j < 3; j++)
            scanf("%f %f %f", &t[i].x[j], &t[i].y[j], &t[i].z[j]);
        printf("Enter colour number (1-15) of triangle %d: ", i + 1);
        scanf("%d", &t[i].color);

        float ux = t[i].x[1] - t[i].x[0], uy = t[i].y[1] - t[i].y[0], uz = t[i].z[1] - t[i].z[0];
        float vx = t[i].x[2] - t[i].x[0], vy = t[i].y[2] - t[i].y[0], vz = t[i].z[2] - t[i].z[0];
        t[i].A = uy * vz - uz * vy;
        t[i].B = uz * vx - ux * vz;
        t[i].C = ux * vy - uy * vx;
        t[i].D = -(t[i].A * t[i].x[0] + t[i].B * t[i].y[0] + t[i].C * t[i].z[0]);
    }


    for (y = 0; y < N; y++)
        for (x = 0; x < N; x++)
        {
            zbuf[y][x] = 1e9;
            fbuf[y][x] = 0;
        }

    for (k = 0; k < n; k++)
    {
        Tri *p = &t[k];
        if (p->C == 0) continue;
        for (y = 0; y < N; y++)
            for (x = 0; x < N; x++)
                if (inside(p, x, y))
                {
                    float z = -(p->A * x + p->B * y + p->D) / p->C;
                    if (z < zbuf[y][x])
                    {
                        zbuf[y][x] = z;
                        fbuf[y][x] = p->color;
                    }
                }
    }

    initwindow(N, N);
    for (y = 0; y < N; y++)
        for (x = 0; x < N; x++)
        {
            putpixel(x, y, fbuf[y][x]);
            for (k = 0; k < n; k++)
                if (fbuf[y][x] == t[k].color) { visible[k]++; break; }
        }

    printf("\nVisible pixels of each triangle:\n");
    for (i = 0; i < n; i++)
        printf("  Triangle %d: %d pixels\n", i + 1, visible[i]);
    printf("Depth at pixel (100,100): %.2f\n", zbuf[100][100]);

    setcolor(WHITE);
    outtextxy(5, 5, (char*)"Z-buffer");

    getch();
    closegraph();
    return 0;
}
