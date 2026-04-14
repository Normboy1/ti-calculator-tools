/* TI-84 Plus CE native program — not a signed Flash App. */
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include <ti/getcsc.h>
#include <ti/real.h>
#include <ti/screen.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define DEG (M_PI / 180.0)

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

static void show_float(const char *title, float v)
{
    char num[24];
    real_t rr = os_FloatToReal(v);

    os_ClrHome();
    os_SetCursorPos(0, 0);
    os_PutStrFull(title);
    os_NewLine();
    os_RealToStr(num, &rr, 0, 1, 6);
    os_PutStrFull(num);
    os_NewLine();
    os_PutStrFull("Any key");
    wait_any_key();
}

static void menu_kin(void)
{
    float zf;
    int z;

    os_ClrHome();
    os_PutStrFull("1 V=V0+AT");
    os_NewLine();
    os_PutStrFull("2 X=V0T+.5AT2");
    os_NewLine();
    os_PutStrFull("3 V^2=V0^2+2AX");
    os_NewLine();
    if (read_float("CHOICE=", &zf)) {
        return;
    }
    z = (int)zf;
    if (z == 1) {
        float v0, a, t, v;
        if (read_float("V0=", &v0) || read_float("A=", &a) || read_float("T=", &t)) {
            return;
        }
        v = v0 + a * t;
        show_float("V", v);
    } else if (z == 2) {
        float v0, t, a, x;
        if (read_float("V0=", &v0) || read_float("T=", &t) || read_float("A=", &a)) {
            return;
        }
        x = v0 * t + .5f * a * t * t;
        show_float("X", x);
    } else if (z == 3) {
        float v, v0, a, x;
        if (read_float("V=", &v) || read_float("V0=", &v0) || read_float("A=", &a)) {
            return;
        }
        x = (v * v - v0 * v0) / (2.f * a);
        show_float("X", x);
    }
}

static void menu_proj(void)
{
    float zf, v, th, g;
    int z;

    os_ClrHome();
    os_PutStrFull("ANGLE DEG");
    os_NewLine();
    os_PutStrFull("1 RANGE 2 TOF");
    os_NewLine();
    os_PutStrFull("3 HMAX");
    os_NewLine();
    if (read_float("CHOICE=", &zf)) {
        return;
    }
    z = (int)zf;
    if (read_float("V=", &v) || read_float("THDEG=", &th) || read_float("G=", &g) || g == 0.f) {
        return;
    }
    {
        float thr = th * (float)DEG;
        if (z == 1) {
            float r = v * v * sinf(2.f * thr) / g;
            show_float("RANGE", r);
        } else if (z == 2) {
            float t = 2.f * v * sinf(thr) / g;
            show_float("TOF", t);
        } else if (z == 3) {
            float h = v * v * powf(sinf(thr), 2.f) / (2.f * g);
            show_float("HMAX", h);
        }
    }
}

static void menu_circ(void)
{
    float zf;
    int z;

    os_ClrHome();
    os_PutStrFull("1 AC=V2/R 2 V=WR");
    os_NewLine();
    os_PutStrFull("3 T=2PI/W");
    os_NewLine();
    if (read_float("CHOICE=", &zf)) {
        return;
    }
    z = (int)zf;
    if (z == 1) {
        float vv, r, a;
        if (read_float("V=", &vv) || read_float("R=", &r) || r == 0.f) {
            return;
        }
        a = vv * vv / r;
        show_float("AC", a);
    } else if (z == 2) {
        float w, r, v;
        if (read_float("W RAD/S=", &w) || read_float("R=", &r)) {
            return;
        }
        v = w * r;
        show_float("V", v);
    } else if (z == 3) {
        float w, t;
        if (read_float("W RAD/S=", &w) || w == 0.f) {
            return;
        }
        t = 2.f * (float)M_PI / w;
        show_float("T", t);
    }
}

static void menu_shm(void)
{
    float zf;
    int z;

    os_ClrHome();
    os_PutStrFull("1 T=2PI SQRT(M/K)");
    os_NewLine();
    os_PutStrFull("2 K=MG/X 3 PE");
    os_NewLine();
    os_PutStrFull("4 PEND T=2PI SQRT(L/G)");
    os_NewLine();
    if (read_float("CHOICE=", &zf)) {
        return;
    }
    z = (int)zf;
    if (z == 1) {
        float m, k, t;
        if (read_float("M=", &m) || read_float("K=", &k) || k <= 0.f || m < 0.f) {
            return;
        }
        t = 2.f * (float)M_PI * sqrtf(m / k);
        show_float("T", t);
    } else if (z == 2) {
        float m, g, x, kk;
        if (read_float("M=", &m) || read_float("G=", &g) || read_float("X=", &x) || x == 0.f) {
            return;
        }
        kk = m * g / x;
        show_float("K", kk);
    } else if (z == 3) {
        float k, x, u;
        if (read_float("K=", &k) || read_float("X=", &x)) {
            return;
        }
        u = .5f * k * x * x;
        show_float("U", u);
    } else if (z == 4) {
        float l, g, t;
        if (read_float("L=", &l) || read_float("G=", &g) || g == 0.f || l < 0.f) {
            return;
        }
        t = 2.f * (float)M_PI * sqrtf(l / g);
        show_float("T", t);
    }
}

static void menu_work(void)
{
    float zf;
    int z;

    os_ClrHome();
    os_PutStrFull("1 W=FD 2 W=-MU MGD");
    os_NewLine();
    if (read_float("CHOICE=", &zf)) {
        return;
    }
    z = (int)zf;
    if (z == 1) {
        float f, d, w;
        if (read_float("F=", &f) || read_float("D=", &d)) {
            return;
        }
        w = f * d;
        show_float("W", w);
    } else if (z == 2) {
        float mu, m, g, d, w;
        if (read_float("MU=", &mu) || read_float("M=", &m) || read_float("G=", &g) || read_float("D=", &d)) {
            return;
        }
        w = -mu * m * g * d;
        show_float("W", w);
    }
}

static void menu_mom(void)
{
    float zf;
    int z;

    os_ClrHome();
    os_PutStrFull("1 ELASTIC 1D");
    os_NewLine();
    os_PutStrFull("2 VCM 3 P=MV");
    os_NewLine();
    if (read_float("CHOICE=", &zf)) {
        return;
    }
    z = (int)zf;
    if (z == 1) {
        float v1i, m1, v2i, m2, v1f, v2f;
        if (read_float("V1I=", &v1i) || read_float("M1=", &m1) || read_float("V2I=", &v2i) || read_float("M2=", &m2) ||
            m1 + m2 == 0.f) {
            return;
        }
        v1f = ((m1 - m2) * v1i + 2.f * m2 * v2i) / (m1 + m2);
        v2f = ((m2 - m1) * v2i + 2.f * m1 * v1i) / (m1 + m2);
        show_float("V1F", v1f);
        show_float("V2F", v2f);
    } else if (z == 2) {
        float m1, v1, m2, v2, vc;
        if (read_float("M1=", &m1) || read_float("V1=", &v1) || read_float("M2=", &m2) || read_float("V2=", &v2) ||
            m1 + m2 == 0.f) {
            return;
        }
        vc = (m1 * v1 + m2 * v2) / (m1 + m2);
        show_float("VCM", vc);
    } else if (z == 3) {
        float m, v, p;
        if (read_float("M=", &m) || read_float("V=", &v)) {
            return;
        }
        p = m * v;
        show_float("P", p);
    }
}

static void menu_therm(void)
{
    float zf;
    int z;

    os_ClrHome();
    os_PutStrFull("1 T=PV/NR SI");
    os_NewLine();
    os_PutStrFull("2 T=PV/NR LATM");
    os_NewLine();
    os_PutStrFull("3 ADIAB T2/T1");
    os_NewLine();
    if (read_float("CHOICE=", &zf)) {
        return;
    }
    z = (int)zf;
    if (z == 1) {
        float p, v, n, t;
        if (read_float("P PA=", &p) || read_float("V M3=", &v) || read_float("N MOL=", &n) || n == 0.f) {
            return;
        }
        t = p * v / (n * 8.314f);
        show_float("T K", t);
    } else if (z == 2) {
        float p, v, n, t;
        if (read_float("P ATM=", &p) || read_float("V L=", &v) || read_float("N MOL=", &n) || n == 0.f) {
            return;
        }
        t = p * v / (n * .0821f);
        show_float("T K", t);
    } else if (z == 3) {
        float t1, v1, v2, y, t2;
        if (read_float("T1=", &t1) || read_float("V1=", &v1) || read_float("V2=", &v2) || read_float("GAMMA=", &y) ||
            v2 == 0.f) {
            return;
        }
        t2 = t1 * powf(v1 / v2, y - 1.f);
        show_float("T2", t2);
    }
}

static void menu_fluid(void)
{
    float zf;
    int z;

    os_ClrHome();
    os_PutStrFull("1 V=SQRT(2GH)");
    os_NewLine();
    os_PutStrFull("2 Q=AV");
    os_NewLine();
    if (read_float("CHOICE=", &zf)) {
        return;
    }
    z = (int)zf;
    if (z == 1) {
        float g, h, v;
        if (read_float("G=", &g) || read_float("H=", &h) || h < 0.f) {
            return;
        }
        v = sqrtf(2.f * g * h);
        show_float("V", v);
    } else if (z == 2) {
        float a, vv, q;
        if (read_float("A=", &a) || read_float("V=", &vv)) {
            return;
        }
        q = a * vv;
        show_float("Q", q);
    }
}

static void menu_rel(void)
{
    float zf;
    int z;

    os_ClrHome();
    os_PutStrFull("1 GAMMA 2 TIME");
    os_NewLine();
    os_PutStrFull("3 LENGTH");
    os_NewLine();
    if (read_float("CHOICE=", &zf)) {
        return;
    }
    z = (int)zf;
    if (z == 1) {
        float v, c, gm;
        if (read_float("V=", &v) || read_float("C=", &c) || c == 0.f || fabsf(v) >= fabsf(c)) {
            return;
        }
        gm = 1.f / sqrtf(1.f - (v / c) * (v / c));
        show_float("GAMMA", gm);
    } else if (z == 2) {
        float t0, v, c, t;
        if (read_float("T0=", &t0) || read_float("V=", &v) || read_float("C=", &c) || c == 0.f || fabsf(v) >= fabsf(c)) {
            return;
        }
        t = t0 / sqrtf(1.f - (v / c) * (v / c));
        show_float("T LAB", t);
    } else if (z == 3) {
        float l0, v, c, l;
        if (read_float("L0=", &l0) || read_float("V=", &v) || read_float("C=", &c) || c == 0.f || fabsf(v) >= fabsf(c)) {
            return;
        }
        l = l0 * sqrtf(1.f - (v / c) * (v / c));
        show_float("L", l);
    }
}

static void menu_const(void)
{
    os_ClrHome();
    os_PutStrFull("G=9.8 C=3E8");
    os_NewLine();
    os_PutStrFull("R=8.314 SI");
    os_NewLine();
    os_PutStrFull("R=.0821 L ATM");
    os_NewLine();
    os_PutStrFull("Any key");
    wait_any_key();
}

static void menu_more(void)
{
    for (;;) {
        uint8_t k;
        int d;

        os_ClrHome();
        os_PutStrFull("MORE PH1250");
        os_NewLine();
        os_PutStrFull("1 MOM 2 THERMO");
        os_NewLine();
        os_PutStrFull("3 FLUID 4 REL");
        os_NewLine();
        os_PutStrFull("5 CONST 0 BACK");

        do {
            k = os_GetCSC();
        } while (k == 0);

        if (k == sk_Clear) {
            return;
        }
        d = csc_to_digit(k);
        if (d == 0) {
            return;
        }
        if (d == 1) {
            menu_mom();
        } else if (d == 2) {
            menu_therm();
        } else if (d == 3) {
            menu_fluid();
        } else if (d == 4) {
            menu_rel();
        } else if (d == 5) {
            menu_const();
        }
    }
}

int main(void)
{
    for (;;) {
        uint8_t k;
        int d;

        os_ClrHome();
        os_PutStrFull("PH1250");
        os_NewLine();
        os_PutStrFull("1 KIN 2 PROJ");
        os_NewLine();
        os_PutStrFull("3 CIRC 4 SHM");
        os_NewLine();
        os_PutStrFull("5 WORK 6 MORE");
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
            menu_kin();
        } else if (d == 2) {
            menu_proj();
        } else if (d == 3) {
            menu_circ();
        } else if (d == 4) {
            menu_shm();
        } else if (d == 5) {
            menu_work();
        } else if (d == 6) {
            menu_more();
        }
    }

    os_ClrHome();
    return 0;
}
