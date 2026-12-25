/* func_L07_1134F0 -- 1156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives a line of the anime woosh random ends, a random speed and pair
 * of colours, according to the move style. The second function draws the 200 lines and
 * fades each one from its colour to the next. As in the retail code, the random
 * blend between two colours adds a low end of zero.
 */

typedef struct WooshParams {
    char pad_00[0x20];
    unsigned int lineColorFrom;             /* 0x20 */
    unsigned int lineColorTo;               /* 0x24 */
    int minSpeed;                           /* 0x28 */
    int maxSpeed;                           /* 0x2C */
    float colorStep;                        /* 0x30 */
} WooshParams;

typedef struct WooshState {
    const WooshParams *params;              /* 0x00 */
    int phase;                              /* 0x04 */
    int moveStyle;                          /* 0x08 */
    float fade;                             /* 0x0C */
    int alpha;                              /* 0x10 */
    int lineAlpha;                          /* 0x14 */
    int scroll;                             /* 0x18 */
} WooshState;

typedef struct WooshPoint {
    short x, y, z;                          /* 0x00 */
} WooshPoint;

typedef struct WooshLine {
    WooshPoint start;                       /* 0x00 */
    WooshPoint end;                         /* 0x06 */
} WooshLine;

typedef struct WooshLineMotion {
    int speed;                              /* 0x00 */
    unsigned int colorFrom;                 /* 0x04 */
    unsigned int colorTo;                   /* 0x08 */
    float colorTime;                        /* 0x0C */
} WooshLineMotion;

extern WooshState D_L07_0039F230;
extern WooshLine D_L07_0039F250[200];
extern WooshLineMotion D_L07_0039FBB0[200];
extern unsigned int D_L07_003A0850;
extern int rand(void);
extern float fabsf(float x);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern void HUD_DrawLine__FssssUiUi(short x0, short y0, short x1, short y1, unsigned int color, unsigned int material);

/* A random number below n, 0 when n is 0. */
static __inline__ int RandomBelow(int n)
{
    return n != 0 ? rand() % n : 0;
}

static __inline__ int RandomInt(int low, int high)
{
    return low + RandomBelow(high - low);
}

static __inline__ float RandomFloat(float low, float high)
{
    return (float)rand() * (1.0f / 2147483648.0f) * (high - low) + low;
}

static __inline__ int IsNear(float a, float b, float tolerance)
{
    return fabsf(a - b) <= tolerance;
}

void func_L07_1134F0(WooshLine *line, WooshLineMotion *motion)
{
    const WooshParams *params = D_L07_0039F230.params;

    if (D_L07_0039F230.moveStyle == 0) {
        line->end.x = line->start.x = RandomBelow(480);
        line->start.y = RandomBelow(272);
        line->end.y = RandomInt(line->start.y, 272) - 272;
        line->start.y -= 272;
    } else if (D_L07_0039F230.moveStyle == 1) {
        line->start.x = RandomBelow(480);
        line->end.x = RandomInt(line->start.x, 480) - 480;
        line->start.x -= 480;
        line->end.y = line->start.y = RandomBelow(272);
    } else if (D_L07_0039F230.moveStyle == 2) {
        int length = RandomBelow(100);
        int x = RandomBelow(480);
        int y;

        line->start.x = x + 240;
        line->end.x = x + length + 240;
        y = RandomBelow(272);
        line->start.y = y - 272;
        line->end.y = y - length - 272;
    }
    line->end.z = 0;
    line->start.z = 0;
    motion->speed = RandomInt(params->minSpeed, params->maxSpeed);
    motion->colorFrom = MU_LerpColor__FUiUif(params->lineColorFrom, params->lineColorTo, RandomFloat(0.0f, 1.0f));
    motion->colorTo = MU_LerpColor__FUiUif(params->lineColorFrom, params->lineColorTo, RandomFloat(0.0f, 1.0f));
    motion->colorTime = 0.0f;
}

void func_L07_1137A8(void)
{
    const WooshParams *params = D_L07_0039F230.params;
    unsigned int i;

    for (i = 0; i < 200; i++) {
        unsigned int color;
        unsigned char arrived;

        D_L07_0039FBB0[i].colorTime += params->colorStep;
        if (D_L07_0039FBB0[i].colorTime > 1.0f) {
            D_L07_0039FBB0[i].colorTime = 1.0f;
        }
        color = MU_LerpColor__FUiUif(D_L07_0039FBB0[i].colorFrom, D_L07_0039FBB0[i].colorTo, D_L07_0039FBB0[i].colorTime);
        color = (color & 0xFFFFFF) | (D_L07_0039F230.lineAlpha << 24);
        arrived = IsNear(D_L07_0039FBB0[i].colorTime, 1.0f, 0.00001f);
        if (arrived) {
            D_L07_0039FBB0[i].colorTime = 0.0f;
            D_L07_0039FBB0[i].colorFrom = D_L07_0039FBB0[i].colorTo;
            D_L07_0039FBB0[i].colorTo = MU_LerpColor__FUiUif(params->lineColorFrom, params->lineColorTo, RandomFloat(0.0f, 1.0f));
        }
        HUD_DrawLine__FssssUiUi(D_L07_0039F250[i].start.x, D_L07_0039F250[i].start.y,
            D_L07_0039F250[i].end.x, D_L07_0039F250[i].end.y, color, D_L07_003A0850);
    }
}
