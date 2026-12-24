/* SentryTurret02Shot_RenderCallback__FPC18DRAW_RenderContextPv -- 556 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the turret shot as three glow cards a little ahead of its position; every card
 * gets a new random width, height and angle on each call.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/06_challax/LEVEL_06_19A678.c.
 */

typedef struct DRAW_RenderContext DRAW_RenderContext;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SentryShot {
    char pad_00[0x20];
    VEC3 velocity;                  /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
} SentryShot;

extern unsigned int D_L04_003D1548;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render,
    const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA,
    int unused, float u0, float u1, float v0, float v1);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656613e-10f);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float GetSine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

void SentryTurret02Shot_RenderCallback__FPC18DRAW_RenderContextPv(const DRAW_RenderContext *render, void *data)
{
    const SentryShot *shot = data;
    VEC3 pos;
    unsigned int i;

    AddScaled(&pos, &shot->pos, &shot->velocity, 0.2f);
    for (i = 0; i < 3; i++) {
        float halfW = RandomFloat(0.5f, 0.75f);
        float halfH = RandomFloat(0.2f, 0.5f);
        float angle = RandomFloat(-3.1415927f, 3.1415927f);
        float cosine = cosf(angle);
        float sine = GetSine(angle, cosine);

        DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(render, &pos, D_L04_003D1548, halfW,
            halfH, 0xFFFFFFFF, cosine, sine, 0, 0.0f, 1.0f, 0.0f, 0.5f);
    }
}
