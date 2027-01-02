/* HUDHELP_Update__Fv -- 1352 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the help box: counts down its caption timer and eases the box open,
 * keeps it up for its display time, then eases it closed again.
 */

typedef struct HudHelpBox {
    float time;         /* 0x00 progress of the current ease */
    float width;        /* 0x04 */
    float height;       /* 0x08 */
    signed char state;  /* 0x0C negative while hidden */
} HudHelpBox;

extern HudHelpBox D_L01_003A2F30;
extern int D_L01_0025CB84;            /* frames left on screen */
extern unsigned char D_L01_0025CB94;
extern unsigned char D_L01_0025CB95;
extern int D_L01_0025CBB4;
extern int D_L01_0025CBB8;

extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern float fabsf(float x);

/* Eases from a to b, slow at both ends. */
static __inline__ float SmoothStep(const float *a, const float *b, float t)
{
    float t2;

    if (t <= 0.0001f) {
        return *a;
    }
    if (t >= 0.999f) {
        return *b;
    }
    t2 = t * t;
    return (*b - *a) * (t2 * -2.0f * t + t2 * 3.0f) + *a;
}

static __inline__ int IsEqual(float a, float b)
{
    return fabsf(a - b) <= 0.00001f;
}

static __inline__ unsigned char EaseIn(float *value, float *time, float from, float to, float step)
{
    unsigned char done;

    *time += step;
    if (*time > 1.0f) {
        *time = 1.0f;
    }
    *value = SmoothStep(&from, &to, *time);
    done = IsEqual(*time, 1.0f);
    if (done) {
        return 1;
    }
    return 0;
}

static __inline__ unsigned char EaseOut(float *value, float *time, float from, float to, float step)
{
    unsigned char done;

    *time -= step;
    if (*time < 0.0f) {
        *time = 0.0f;
    }
    *value = SmoothStep(&from, &to, *time);
    done = IsEqual(*time, 0.0f);
    if (done) {
        return 1;
    }
    return 0;
}

void HUDHELP_Update__Fv(void)
{
    if (D_L01_0025CBB4 != 0) {
        if (--D_L01_0025CBB4 == 0) {
            D_L01_0025CBB8 = 0;
        }
    }

    switch (D_L01_003A2F30.state) {
    case 0:
        if (EaseIn(&D_L01_003A2F30.width, &D_L01_003A2F30.time, 0.0f, 1.0f, 1.0f / (0.2f * 25.0f))) {
            D_L01_003A2F30.state = 1;
            D_L01_003A2F30.time = 0.0f;
        }
        break;
    case 1:
        if (EaseIn(&D_L01_003A2F30.height, &D_L01_003A2F30.time, 0.1f, 1.0f, 1.0f / (0.15f * 25.0f))) {
            D_L01_003A2F30.state = 2;
        }
        break;
    case 2:
        if (--D_L01_0025CB84 == 0) {
            D_L01_003A2F30.state = 3;
            D_L01_003A2F30.time = 0.0f;
            if (D_L01_0025CB95) {
                D_L01_0025CB94 = 1;
                D_L01_0025CB95 = 0;
                HUDSOUND_Play__F9eHUDSOUND(2);
            }
        }
        break;
    case 3:
        if (EaseIn(&D_L01_003A2F30.height, &D_L01_003A2F30.time, 1.0f, 0.1f, 1.0f / (0.15f * 25.0f))) {
            D_L01_003A2F30.time = 1.0f;
            D_L01_003A2F30.state = 4;
        }
        break;
    case 4:
        if (EaseOut(&D_L01_003A2F30.width, &D_L01_003A2F30.time, 0.0f, 1.0f, 1.0f / (0.2f * 25.0f))) {
            D_L01_003A2F30.state = -1;
        }
        break;
    }
}
