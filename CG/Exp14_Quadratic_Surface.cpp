// Experiment 14: Implementation and Visualization of Quadratic Surface Equation
#include <graphics.h>
#include <stdio.h>
#include <math.h>
#define PI 3.14159265

float a, b, c, th, al;
int type;

void surf(float u, float v, float *x, float *y, float *z)
{
    if (type == 1)
    {
        *x = a * cos(u) * cos(v);
        *y = b * cos(u) * sin(v);
        *z = c * sin(u);
    }
    else if (type == 2)
    {
        *x = a * sqrt(1 + u * u) * cos(v);
        *y = b * sqrt(1 + u * u) * sin(v);
        *z = c * u;
    }
    else
    {
        *x = a * u * cos(v);
        *y = b * u * sin(v);
        *z = c * u * u;
    }
}

void proj(float x, float y, float z, int *sx, int *sy)
{
    float x1 = x * cos(th) - y * sin(th);
    float y1 = x * sin(th) + y * cos(th);
    *sx = 300 + x1;
    *sy = 250 - (y1 * sin(al) + z * cos(al));
}

float lhs(float x, float y, float z)
{
    if (type == 1) return x * x / (a * a) + y * y / (b * b) + z * z / (c * c);
    if (type == 2) return x * x / (a * a) + y * y / (b * b) - z * z / (c * c);
    return x * x / (a * a) + y * y / (b * b) - z / c;
}

int main()
{
    float u, v, x, y, z, u1, u2, tdeg, adeg;
    int sx, sy, px, py, i, j;
    const char *eq[3] = {"x^2/a^2 + y^2/b^2 + z^2/c^2 = 1", "x^2/a^2 + y^2/b^2 - z^2/c^2 = 1", "x^2/a^2 + y^2/b^2 = z/c"};
    const char *nm[3] = {"Ellipsoid", "Hyperboloid of one sheet", "Elliptic paraboloid"};
    float rhs[3] = {1, 1, 0};

    printf("Quadratic surfaces:\n 1. Ellipsoid\n 2. Hyperboloid of one sheet\n 3. Elliptic paraboloid\n");
    printf("Enter your choice: ");
    scanf("%d", &type);
    printf("Enter semi-axes (a b c): ");
    scanf("%f %f %f", &a, &b, &c);
    printf("Enter rotation about z-axis (degrees): ");
    scanf("%f", &tdeg);
    printf("Enter tilt angle (degrees): ");
    scanf("%f", &adeg);
    th = tdeg * PI / 180;
    al = adeg * PI / 180;

    if (type == 1) { u1 = -PI / 2; u2 = PI / 2; }
    else if (type == 2) { u1 = -1.5; u2 = 1.5; }
    else { u1 = 0; u2 = 1.5; }

    printf("\nVerification at sample points:\n");
    printf("    x        y        z      LHS\n");
    for (i = 0; i < 4; i++)
    {
        u = u1 + (u2 - u1) * (i + 1) / 5.0;
        v = i * PI / 2 + 0.5;
        surf(u, v, &x, &y, &z);
        printf(" %7.2f  %7.2f  %7.2f  %.4f\n", x, y, z, lhs(x, y, z));
    }
    printf("Expected value of LHS: %.1f\n", rhs[type - 1]);

    initwindow(600, 500);

    setcolor(LIGHTCYAN);
    for (i = 0; i <= 12; i++)
    {
        u = u1 + (u2 - u1) * i / 12.0;
        surf(u, 0, &x, &y, &z);
        proj(x, y, z, &px, &py);
        for (j = 1; j <= 60; j++)
        {
            v = 2 * PI * j / 60.0;
            surf(u, v, &x, &y, &z);
            proj(x, y, z, &sx, &sy);
            line(px, py, sx, sy);
            px = sx; py = sy;
        }
    }

    setcolor(LIGHTGREEN);
    for (j = 0; j < 24; j++)
    {
        v = 2 * PI * j / 24.0;
        surf(u1, v, &x, &y, &z);
        proj(x, y, z, &px, &py);
        for (i = 1; i <= 40; i++)
        {
            u = u1 + (u2 - u1) * i / 40.0;
            surf(u, v, &x, &y, &z);
            proj(x, y, z, &sx, &sy);
            line(px, py, sx, sy);
            px = sx; py = sy;
        }
    }

    setcolor(WHITE);
    outtextxy(10, 10, (char*)nm[type - 1]);
    outtextxy(10, 30, (char*)eq[type - 1]);

    getch();
    closegraph();
    return 0;
}
