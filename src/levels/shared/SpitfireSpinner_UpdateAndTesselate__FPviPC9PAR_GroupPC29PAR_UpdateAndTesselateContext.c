/* SpitfireSpinner_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext -- 1180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ages the spinners of a group, drops the dead ones, fades and resizes the
 * others, draws the visible ones as rotated 2D cards and moves them on. The cosine
 * and the sine of one angle are computed again for each use, as in the retail.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct DRAW_RenderContext {
    float m[4][4];                  /* 0x00 */
    char pad_40[0x8C];
    float limitX;                   /* 0xCC */
    float limitY;                   /* 0xD0 */
    float scaleX;                   /* 0xD4 */
    float scaleY;                   /* 0xD8 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    const DRAW_RenderContext *render;   /* 0x00 */
} PAR_UpdateAndTesselateContext;

typedef struct PAR_Group {
    struct PAR_Group *previous;     /* 0x00 */
    struct PAR_Group *next;         /* 0x04 */
    void *data;                     /* 0x08 */
    unsigned short first;           /* 0x0C */
    unsigned short count;           /* 0x0E */
    unsigned short system;          /* 0x10 */
} PAR_Group;

typedef struct SpitfireSpinner {
    VEC3 pos;                       /* 0x00 */
    VEC3 velocity;                  /* 0x0C */
    int unk_18;
    unsigned int color;             /* 0x1C */
    float age;                      /* 0x20 */
    float rate;                     /* 0x24 */
    float angle;                    /* 0x28 */
    int unk_2C;
    float startSize;                /* 0x30 */
    float endSize;                  /* 0x34 */
    int alpha;                      /* 0x38 */
} SpitfireSpinner;

extern float cosf(float x);
extern float sinf(float x);
extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render,
    const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA,
    int unused, float u0, float u1, float v0, float v1);

static __inline__ int LerpInt(int a, int b, float t)
{
    return (int)((float)(b - a) * t) + a;
}

static __inline__ float LerpFloat(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ void LimitTo(float *value, const float *max)
{
    if (*value > *max) {
        *value = *max;
    }
}

static __inline__ void Add(VEC3 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

int SpitfireSpinner_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *unused, int unusedCount,
    const PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render = context->render;
    float limitX = render->limitX;
    float limitY = render->limitY;
    float scaleX = render->scaleX;
    float scaleY = render->scaleY;
    float m00 = render->m[0][0];
    float m01 = render->m[0][1];
    float m03 = render->m[0][3];
    float m10 = render->m[1][0];
    float m11 = render->m[1][1];
    float m13 = render->m[1][3];
    float m20 = render->m[2][0];
    float m21 = render->m[2][1];
    float m23 = render->m[2][3];
    float m30 = render->m[3][0];
    float m31 = render->m[3][1];
    float m33 = render->m[3][3];
    PAR_Group *node;

    for (node = group->next; node != group; node = node->next) {
        SpitfireSpinner *first = (SpitfireSpinner *)node->data + node->first;
        SpitfireSpinner *end = first + node->count;
        SpitfireSpinner *p = first;

        do {
            float size;
            unsigned int color;

            if (p->age >= 1.0f) {
                if (p == first) {
                    first++;
                    p++;
                } else {
                    *p = *--end;
                }
                continue;
            } else {
                {
                    float limit = 1.0f;

                    p->age += p->rate;
                    LimitTo(&p->age, &limit);
                }
                color = (p->color & 0xFFFFFF) | (LerpInt(p->alpha, 0, p->age) << 24);
                size = LerpFloat(p->startSize, p->endSize, p->age);
                /* Skip the card when it is behind the camera or completely off screen. */
                do {
                    float x = p->pos.x * m00 + p->pos.y * m10 + p->pos.z * m20 + m30;
                    float y = p->pos.x * m01 + p->pos.y * m11 + p->pos.z * m21 + m31;
                    float w = p->pos.x * m03 + p->pos.y * m13 + p->pos.z * m23 + m33;
                    float inv, screenX, screenY, half, sx, sy, cosX, sinY, sinX, cosY, extentX, extentY;

                    if (w < 0.1f) goto next;
                    inv = 1.0f / w;
                    screenX = x * inv;
                    screenY = y * inv;
                    half = size * inv;
                    sx = scaleX * half;
                    cosX = cosf(p->angle) * sx;
                    sy = scaleY * half;
                    sinY = sinf(p->angle) * sy;
                    sinX = sinf(p->angle) * sx;
                    cosY = cosf(p->angle) * sy;
                    extentX = fabsf(screenX) - fabsf(cosX) - fabsf(sinX);
                    extentY = fabsf(screenY) - fabsf(sinY) - fabsf(cosY);
                    if (limitX < extentX) goto next;
                    if (limitY < extentY) goto next;
                } while (0);
                DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &p->pos,
                    PAR_GetSystemMaterial__Fi(group->system), size, size, color, cosf(p->angle), sinf(p->angle), 0,
                    0.0f, 1.0f, 0.0f, 1.0f);
                Add(&p->pos, &p->velocity);
            }
        next:
            p++;
        } while (p != end);
        node->count = end - first;
        node->first = first - (SpitfireSpinner *)node->data;
    }
    return 0;
}
