// Experiment 18: Implementation of Subdivision Algorithm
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
int n;
int visible[10];
int cntBg = 0, cntFill = 0, cntPixel = 0, cntSplit = 0;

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

float depth(Tri *p, float x, float y)
{
    return -(p->A * x + p->B * y + p->D) / p->C;
}

int overlap(Tri *p, int x, int y, int s)
{
    float minx = p->x[0], maxx = p->x[0], miny = p->y[0], maxy = p->y[0];
    for (int i = 1; i < 3; i++)
    {
        if (p->x[i] < minx) minx = p->x[i];
        if (p->x[i] > maxx) maxx = p->x[i];
        if (p->y[i] < miny) miny = p->y[i];
        if (p->y[i] > maxy) maxy = p->y[i];
    }
    return !(maxx < x || minx > x + s - 1 || maxy < y || miny > y + s - 1);
}

void fill(int x, int y, int s, int id)
{
    for (int j = y; j < y + s; j++)
        for (int i = x; i < x + s; i++)
        {
            putpixel(i, j, id < 0 ? 0 : t[id].color);
            if (id >= 0) visible[id]++;
        }
}

void area(int x, int y, int s)
{
    int list[10], m = 0, i, k;
    for (i = 0; i < n; i++)
        if (t[i].C != 0 && overlap(&t[i], x, y, s))
            list[m++] = i;

    if (m == 0)
    {
        fill(x, y, s, -1);
        cntBg++;
        return;
    }

    float cx[4] = {(float)x, (float)(x + s - 1), (float)x, (float)(x + s - 1)};
    float cy[4] = {(float)y, (float)y, (float)(y + s - 1), (float)(y + s - 1)};

    for (i = 0; i < m; i++)
    {
        Tri *p = &t[list[i]];
        int sur = 1;
        for (k = 0; k < 4; k++)
            if (!inside(p, cx[k], cy[k])) sur = 0;
        if (!sur) continue;

        int front = 1;
        for (int j = 0; j < m; j++)
        {
            if (j == i) continue;
            for (k = 0; k < 4; k++)
                if (depth(p, cx[k], cy[k]) >= depth(&t[list[j]], cx[k], cy[k])) front = 0;
        }
        if (front)
        {
            fill(x, y, s, list[i]);
            cntFill++;
            return;
        }
    }

    if (s == 1)
    {
        int best = -1;
        float bz = 1e9;
        for (i = 0; i < m; i++)
            if (inside(&t[list[i]], x, y))
            {
                float z = depth(&t[list[i]], x, y);
                if (z < bz) { bz = z; best = list[i]; }
            }
        fill(x, y, 1, best);
        cntPixel++;
        return;
    }

    cntSplit++;
    int h = s / 2;
    area(x, y, h);
    area(x + h, y, h);
    area(x, y + h, h);
    area(x + h, y + h, h);
}

int main()
{
    int i, j;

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

    initwindow(N, N);
    area(0, 0, N);

    printf("\nVisible pixels of each triangle:\n");
    for (i = 0; i < n; i++)
        printf("  Triangle %d: %d pixels\n", i + 1, visible[i]);

    setcolor(WHITE);
    outtextxy(5, 5, (char*)"Subdivision");

    getch();
    closegraph();
    return 0;
}
