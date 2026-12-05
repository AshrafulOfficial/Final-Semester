// Experiment 17: Implementation of Scan Line Algorithm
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

int main()
{
    int n, i, j, k, x, y;
    int visible[10] = {0};
    int line[N], lineId[N];
    float zline[N];
    int sample = 100;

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

    printf("Enter scan line number to display (0-255): ");
    scanf("%d", &sample);

    initwindow(N, N);

    for (y = 0; y < N; y++)
    {
        for (x = 0; x < N; x++)
        {
            line[x] = 0;
            lineId[x] = -1;
            zline[x] = 1e9;
        }

        if (y == sample) printf("\nScan line y = %d\n", y);

        for (k = 0; k < n; k++)
        {
            Tri *p = &t[k];
            if (p->C == 0) continue;
            float xl = 1e9, xr = -1e9;
            for (i = 0; i < 3; i++)
            {
                j = (i + 1) % 3;
                float ya = p->y[i], yb = p->y[j], xa = p->x[i], xb = p->x[j];
                if (ya == yb)
                {
                    if (ya == y)
                    {
                        if (xa < xl) xl = xa;
                        if (xb < xl) xl = xb;
                        if (xa > xr) xr = xa;
                        if (xb > xr) xr = xb;
                    }
                }
                else if ((y >= ya && y <= yb) || (y >= yb && y <= ya))
                {
                    float xi = xa + (y - ya) * (xb - xa) / (yb - ya);
                    if (xi < xl) xl = xi;
                    if (xi > xr) xr = xi;
                }
            }
            if (xl > xr) continue;
            int a = ceil(xl - 0.0001), b = floor(xr + 0.0001);
            if (a < 0) a = 0;
            if (b > N - 1) b = N - 1;
            for (x = a; x <= b; x++)
            {
                float z = -(p->A * x + p->B * y + p->D) / p->C;
                if (z < zline[x])
                {
                    zline[x] = z;
                    line[x] = p->color;
                    lineId[x] = k;
                }
            }
        }

        for (x = 0; x < N; x++)
        {
            putpixel(x, y, line[x]);
            if (lineId[x] >= 0) visible[lineId[x]]++;
        }

        if (y == sample)
        {
            printf("  Visible runs on this scan line:\n");
            x = 0;
            while (x < N)
            {
                int s = x;
                while (x < N && lineId[x] == lineId[s]) x++;
                if (lineId[s] >= 0)
                    printf("    x = %d to %d : Triangle %d\n", s, x - 1, lineId[s] + 1);
            }
        }
    }

    printf("\nVisible pixels of each triangle:\n");
    for (i = 0; i < n; i++)
        printf("  Triangle %d: %d pixels\n", i + 1, visible[i]);

    setcolor(WHITE);
    outtextxy(5, 5, (char*)"Scan-line");

    getch();
    closegraph();
    return 0;
}
