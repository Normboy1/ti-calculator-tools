/* TI-84 Plus CE native program (not a signed Flash App). */
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <ti/getcsc.h> /* sk_* */
#include <ti/real.h>
#include <ti/screen.h>
#include <ti/vars.h>

#define SIMPSON_N 128

static void wait_any_key(void)
{
    while (!os_GetCSC()) {
    }
}

static int csc_to_digit(uint8_t k)
{
    switch (k) {
    case sk_1:
        return 1;
    case sk_2:
        return 2;
    case sk_3:
        return 3;
    case sk_4:
        return 4;
    case sk_5:
        return 5;
    case sk_6:
        return 6;
    case sk_7:
        return 7;
    case sk_8:
        return 8;
    case sk_9:
        return 9;
    case sk_0:
        return 0;
    default:
        return -1;
    }
}

static int read_float(const char *prompt, float *out)
{
    char buf[48];

    os_ClrHome();
    os_SetCursorPos(0, 0);
    os_GetStringInput(prompt, buf, sizeof buf);
    char *end = NULL;
    real_t r = os_StrToReal(buf, &end);
    if (end == buf) {
        return -1;
    }
    *out = os_RealToFloat(&r);
    return 0;
}

static float eval_y1_at(float x)
{
    real_t rx = os_FloatToReal(x);

    if (os_SetRealVar(OS_VAR_X, &rx) != 0) {
        return NAN;
    }
    if (os_EvalVar(OS_VAR_Y1) != 0) {
        return NAN;
    }
    uint8_t type;
    void *ans = os_GetAnsData(&type);
    if (ans == NULL || type != OS_TYPE_REAL) {
        return NAN;
    }
    return os_RealToFloat((real_t *)ans);
}

static float simpson_y1(float a, float b)
{
    const int n = SIMPSON_N;
    double h = (double)(b - a) / (double)n;
    double sum = (double)eval_y1_at(a) + (double)eval_y1_at(b);
    int i;

    if (isnan(sum)) {
        return NAN;
    }

    for (i = 1; i < n; i++) {
        float xi = a + (float)(i * h);
        float yi = eval_y1_at(xi);
        if (isnan(yi)) {
            return NAN;
        }
        double coeff = (i % 2 == 0) ? 2.0 : 4.0;
        sum += coeff * (double)yi;
    }
    return (float)(sum * h / 3.0);
}

static void show_result_float(const char *title, float v)
{
    char line[64];
    char num[20];

    os_ClrHome();
    os_SetCursorPos(0, 0);
    os_PutStrFull(title);
    os_NewLine();
    if (isnan(v)) {
        os_PutStrFull("Error (check Y1 / X)");
    } else {
        real_t rr = os_FloatToReal(v);
        os_RealToStr(num, &rr, 0, 1, 6);
        snprintf(line, sizeof line, "%s", num);
        os_PutStrFull(line);
    }
    os_NewLine();
    os_PutStrFull("Any key");
    wait_any_key();
}

static void menu_fnint(void)
{
    float a, b, s;

    os_ClrHome();
    os_SetCursorPos(0, 0);
    os_PutStrFull("Put integrand in Y1");
    os_NewLine();
    os_PutStrFull("X is integration var");
    os_NewLine();
    os_PutStrFull("Any key");
    wait_any_key();

    if (read_float("A=", &a) || read_float("B=", &b)) {
        show_result_float("Bad input", NAN);
        return;
    }
    s = simpson_y1(a, b);
    show_result_float("Integral~", s);
}

static void menu_arc(void)
{
    float a, b, s;

    os_ClrHome();
    os_SetCursorPos(0, 0);
    os_PutStrFull("Put |r'(t)| in Y1");
    os_NewLine();
    os_PutStrFull("Use X as t");
    os_NewLine();
    os_PutStrFull("Any key");
    wait_any_key();

    if (read_float("A=", &a) || read_float("B=", &b)) {
        show_result_float("Bad input", NAN);
        return;
    }
    s = simpson_y1(a, b);
    show_result_float("Arc length~", s);
}

static void menu_dot(void)
{
    float u1, u2, u3, v1, v2, v3, d;

    if (read_float("U1=", &u1) || read_float("U2=", &u2) || read_float("U3=", &u3) ||
        read_float("V1=", &v1) || read_float("V2=", &v2) || read_float("V3=", &v3)) {
        show_result_float("Bad input", NAN);
        return;
    }
    d = u1 * v1 + u2 * v2 + u3 * v3;
    show_result_float("Dot", d);
}

static void menu_cross(void)
{
    float u1, u2, u3, v1, v2, v3;
    float c1, c2, c3;
    char line[64];

    if (read_float("U1=", &u1) || read_float("U2=", &u2) || read_float("U3=", &u3) ||
        read_float("V1=", &v1) || read_float("V2=", &v2) || read_float("V3=", &v3)) {
        show_result_float("Bad input", NAN);
        return;
    }
    c1 = u2 * v3 - u3 * v2;
    c2 = u3 * v1 - u1 * v3;
    c3 = u1 * v2 - u2 * v1;

    os_ClrHome();
    os_SetCursorPos(0, 0);
    os_PutStrFull("UxV");
    os_NewLine();
    snprintf(line, sizeof line, "1:%g", (double)c1);
    os_PutStrFull(line);
    os_NewLine();
    snprintf(line, sizeof line, "2:%g", (double)c2);
    os_PutStrFull(line);
    os_NewLine();
    snprintf(line, sizeof line, "3:%g", (double)c3);
    os_PutStrFull(line);
    os_NewLine();
    os_PutStrFull("Any key");
    wait_any_key();
}

static void menu_mag(void)
{
    float x, y, z, m;

    if (read_float("X=", &x) || read_float("Y=", &y) || read_float("Z=", &z)) {
        show_result_float("Bad input", NAN);
        return;
    }
    m = sqrtf(x * x + y * y + z * z);
    show_result_float("|V|", m);
}

static void menu_dist(void)
{
    float a, b, c, x, y, z, d;

    if (read_float("P1 X=", &a) || read_float("P1 Y=", &b) || read_float("P1 Z=", &c) ||
        read_float("P2 X=", &x) || read_float("P2 Y=", &y) || read_float("P2 Z=", &z)) {
        show_result_float("Bad input", NAN);
        return;
    }
    d = sqrtf((x - a) * (x - a) + (y - b) * (y - b) + (z - c) * (z - c));
    show_result_float("Dist", d);
}

static void menu_geo(void)
{
    float a, r, nf;
    int n;
    double s;
    real_t nreal;

    if (read_float("A=", &a) || read_float("R=", &r) || read_float("N=", &nf)) {
        show_result_float("Bad input", NAN);
        return;
    }
    nreal = os_FloatToReal(nf);
    n = (int)os_RealToInt24(&nreal);
    if (n < 0) {
        show_result_float("N<0", NAN);
        return;
    }
    if (fabsf(r - 1.f) < 1e-12f) {
        s = (double)a * (double)(n + 1);
    } else {
        s = (double)a * (1.0 - pow((double)r, (double)(n + 1))) / (1.0 - (double)r);
    }
    show_result_float("Partial sum", (float)s);
}

static void menu_angle(void)
{
    float u1, u2, u3, v1, v2, v3;
    float dot, mu, mv, c, ang;

    if (read_float("U1=", &u1) || read_float("U2=", &u2) || read_float("U3=", &u3) ||
        read_float("V1=", &v1) || read_float("V2=", &v2) || read_float("V3=", &v3)) {
        show_result_float("Bad input", NAN);
        return;
    }
    dot = u1 * v1 + u2 * v2 + u3 * v3;
    mu = sqrtf(u1 * u1 + u2 * u2 + u3 * u3);
    mv = sqrtf(v1 * v1 + v2 * v2 + v3 * v3);
    if (mu < 1e-12f || mv < 1e-12f) {
        show_result_float("Zero vector", NAN);
        return;
    }
    c = dot / (mu * mv);
    if (c > 1.f) {
        c = 1.f;
    }
    if (c < -1.f) {
        c = -1.f;
    }
    ang = atan2f(sqrtf(1.f - c * c), c);
    show_result_float("Angle rad", ang);
}

int main(void)
{
    for (;;) {
        uint8_t k;
        int d;

        os_ClrHome();
        os_SetCursorPos(0, 0);
        os_PutStrFull("M1172  (PRGM)");
        os_NewLine();
        os_PutStrFull("1 FNINT Y1");
        os_NewLine();
        os_PutStrFull("2 ARC |r'| Y1");
        os_NewLine();
        os_PutStrFull("3 DOT  4 CROSS");
        os_NewLine();
        os_PutStrFull("5 MAG  6 DIST");
        os_NewLine();
        os_PutStrFull("7 GEO  8 ANGLE");
        os_NewLine();
        os_PutStrFull("0 QUIT");

        do {
            k = os_GetCSC();
        } while (k == 0);

        if (k == sk_Clear) {
            break;
        }

        d = csc_to_digit(k);
        if (d == 0) {
            break;
        }
        if (d == 1) {
            menu_fnint();
        } else if (d == 2) {
            menu_arc();
        } else if (d == 3) {
            menu_dot();
        } else if (d == 4) {
            menu_cross();
        } else if (d == 5) {
            menu_mag();
        } else if (d == 6) {
            menu_dist();
        } else if (d == 7) {
            menu_geo();
        } else if (d == 8) {
            menu_angle();
        }
    }

    os_ClrHome();
    return 0;
}
