// Experiment 11: Implementation of Polygon Clipping Using the Weiler-Atherton Polygon Clipping Algorithm
#include <graphics.h>
#include <stdio.h>
#include <math.h>
#define OX 50
#define OY 450

struct Node
{
    float x, y, s;
    int type, used;
};

float xmin, ymin, xmax, ymax, W, H, P;
float sx[50], sy[50];
int n, cnt = 0;
Node nd[200];
float px[10][60], py[10][60];
int plen[10], np = 0;

void L(float x1, float y1, float x2, float y2)
{
    line(OX + x1, OY - y1, OX + x2, OY - y2);
}

float perim(float x, float y)
{
    if (fabs(x - xmin) < 0.01) return y - ymin;
    if (fabs(y - ymax) < 0.01) return H + (x - xmin);
    if (fabs(x - xmax) < 0.01) return H + W + (ymax - y);
    return 2 * H + W + (xmax - x);
}

int lb(float x1, float y1, float x2, float y2, float *t1, float *t2)
{
    float dx = x2 - x1, dy = y2 - y1;
    float p[4] = {-dx, dx, -dy, dy};
    float q[4] = {x1 - xmin, xmax - x1, y1 - ymin, ymax - y1};
    *t1 = 0;
    *t2 = 1;
    for (int i = 0; i < 4; i++)
    {
        if (p[i] == 0)
        {
            if (q[i] < 0) return 0;
        }
        else
        {
            float r = q[i] / p[i];
            if (p[i] < 0) { if (r > *t1) *t1 = r; }
            else { if (r < *t2) *t2 = r; }
        }
    }
    return *t1 < *t2;
}

void addNode(float x, float y, int type)
{
    nd[cnt].x = x;
    nd[cnt].y = y;
    nd[cnt].type = type;
    nd[cnt].used = 0;
    nd[cnt].s = (type == 0) ? 0 : perim(x, y);
    cnt++;
}

void addPt(float x, float y)
{
    px[np][plen[np]] = x;
    py[np][plen[np]] = y;
    plen[np]++;
}

int insideWin(float x, float y)
{
    return x >= xmin && x <= xmax && y >= ymin && y <= ymax;
}

int insidePoly(float x, float y)
{
    int c = 0;
    for (int i = 0; i < n; i++)
    {
        int j = (i + 1) % n;
        if ((sy[i] > y) != (sy[j] > y))
        {
            float xi = sx[i] + (y - sy[i]) * (sx[j] - sx[i]) / (sy[j] - sy[i]);
            if (x < xi) c = !c;
        }
    }
    return c;
}

int main()
{
    int i, j, k, ne = 0;
    float area = 0, cx[4], cy[4], cs[4];

    printf("Enter clipping window (xmin ymin xmax ymax): ");
    scanf("%f %f %f %f", &xmin, &ymin, &xmax, &ymax);
    printf("Enter number of polygon vertices: ");
    scanf("%d", &n);
    for (i = 0; i < n; i++)
    {
        printf("Enter vertex %d (x y): ", i + 1);
        scanf("%f %f", &sx[i], &sy[i]);
    }

    W = xmax - xmin;
    H = ymax - ymin;
    P = 2 * (W + H);
    cx[0] = xmin; cy[0] = ymin; cs[0] = 0;
    cx[1] = xmin; cy[1] = ymax; cs[1] = H;
    cx[2] = xmax; cy[2] = ymax; cs[2] = H + W;
    cx[3] = xmax; cy[3] = ymin; cs[3] = 2 * H + W;

    for (i = 0; i < n; i++)
    {
        j = (i + 1) % n;
        area += sx[i] * sy[j] - sx[j] * sy[i];
    }
    if (area > 0)
    {
        for (i = 0; i < n / 2; i++)
        {
            float t = sx[i]; sx[i] = sx[n - 1 - i]; sx[n - 1 - i] = t;
            t = sy[i]; sy[i] = sy[n - 1 - i]; sy[n - 1 - i] = t;
        }
    }

    for (i = 0; i < n; i++)
    {
        float t1, t2;
        j = (i + 1) % n;
        addNode(sx[i], sy[i], 0);
        if (lb(sx[i], sy[i], sx[j], sy[j], &t1, &t2))
        {
            float dx = sx[j] - sx[i], dy = sy[j] - sy[i];
            if (t1 > 0.0001)
            {
                addNode(sx[i] + t1 * dx, sy[i] + t1 * dy, 1);
                ne++;
            }
            if (t2 < 0.9999)
                addNode(sx[i] + t2 * dx, sy[i] + t2 * dy, 2);
        }
    }


    if (ne == 0)
    {
        if (insideWin(sx[0], sy[0]))
            for (i = 0; i < n; i++) addPt(sx[i], sy[i]);
        else if (insidePoly(xmin, ymin))
            for (i = 0; i < 4; i++) addPt(cx[i], cy[i]);
        if (plen[0] > 0) np = 1;
    }
    else
    {
        int guard = 0;
        while (guard++ < 10)
        {
            int start = -1;
            for (i = 0; i < cnt; i++)
                if (nd[i].type == 1 && !nd[i].used) { start = i; break; }
            if (start < 0) break;

            int cur = start;
            do
            {
                addPt(nd[cur].x, nd[cur].y);
                nd[cur].used = 1;
                k = (cur + 1) % cnt;
                while (nd[k].type != 2)
                {
                    addPt(nd[k].x, nd[k].y);
                    k = (k + 1) % cnt;
                }
                addPt(nd[k].x, nd[k].y);

                int best = -1;
                float bd = 1e9;
                for (j = 0; j < cnt; j++)
                    if (nd[j].type == 1)
                    {
                        float d = fmod(nd[j].s - nd[k].s + P, P);
                        if (d < bd) { bd = d; best = j; }
                    }

                int first = -1;
                float fd = 1e9;
                for (j = 0; j < 4; j++)
                {
                    float d = fmod(cs[j] - nd[k].s + P, P);
                    if (d > 0.001 && d < fd) { fd = d; first = j; }
                }
                for (j = 0; j < 4; j++)
                {
                    int c = (first + j) % 4;
                    float d = fmod(cs[c] - nd[k].s + P, P);
                    if (d > 0.001 && d < bd - 0.001) addPt(cx[c], cy[c]);
                    else break;
                }
                cur = best;
            } while (cur != start);
            np++;
        }
    }

    printf("\nNumber of clipped polygons: %d\n", np);
    for (i = 0; i < np; i++)
    {
        printf("Polygon %d:\n", i + 1);
        for (j = 0; j < plen[i]; j++)
            printf("  (%.2f, %.2f)\n", px[i][j], py[i][j]);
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
    for (i = 0; i < n; i++)
    {
        j = (i + 1) % n;
        L(sx[i], sy[i], sx[j], sy[j]);
    }

    setcolor(LIGHTGREEN);
    for (i = 0; i < np; i++)
        for (j = 0; j < plen[i]; j++)
        {
            k = (j + 1) % plen[i];
            L(px[i][j], py[i][j], px[i][k], py[i][k]);
            L(px[i][j] + 1, py[i][j], px[i][k] + 1, py[i][k]);
            L(px[i][j], py[i][j] + 1, px[i][k], py[i][k] + 1);
        }

    setcolor(WHITE);
    outtextxy(10, 10, (char*)"Weiler-Atherton Polygon Clipping");
    outtextxy(10, 30, (char*)"White : Clipping window");
    setcolor(RED);
    outtextxy(10, 45, (char*)"Red   : Original polygon");
    setcolor(LIGHTGREEN);
    outtextxy(10, 60, (char*)"Green : Clipped polygons");

    getch();
    closegraph();
    return 0;
}
