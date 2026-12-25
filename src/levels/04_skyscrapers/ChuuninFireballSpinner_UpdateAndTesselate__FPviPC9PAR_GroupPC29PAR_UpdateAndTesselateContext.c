/* ChuuninFireballSpinner_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext -- 1356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Limits a group to what the vertex buffer holds, ages its spinners, drops the dead
 * ones, fades and resizes the others, draws the visible ones as rotated 2D cards with
 * a shrinking glow while they are young, and moves them on. The cosine and the sine
 * of one angle are computed twice each, as in the retail. The card returned by
 * the drawing call is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

/* One vertex of the output buffer. */
typedef struct CardVertex {
    char unk_00[0x10];
} CardVertex;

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

typedef struct ChuuninFireballSpinner {
    VEC3 pos;                       /* 0x00 */
    VEC3 velocity;                  /* 0x0C */
    unsigned int glowColor;         /* 0x18 */
    unsigned int color;             /* 0x1C */
    float age;                      /* 0x20 */
    float rate;                     /* 0x24 */
    float angle;                    /* 0x28 */
    int unk_2C;
    float startSize;                /* 0x30 */
    float endSize;                  /* 0x34 */
    int alpha;                      /* 0x38 */
} ChuuninFireballSpinner;

extern float cosf(float x);
extern float sinf(float x);
extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void *DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(const DRAW_RenderContext *render,
    const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, float angle, int index,
    float u0, float u1, float v0, float v1);
extern void DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(const VEC3 *pos, unsigned int material, float width, float height,
    unsigned int color, int index, float angle, int flag);

static __inline__ int LerpInt(int a, int b, float t)
{
    return (int)((float)(b - a) * t) + a;
}

static __inline__ float LerpFloat(const float *a, const float *b, float t)
{
    return (*b - *a) * t + *a;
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

int ChuuninFireballSpinner_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *buffer, int count,
    const PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    CardVertex *vertices = (CardVertex *)buffer;
    CardVertex *verticesEnd = vertices + count;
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
        ChuuninFireballSpinner *first;
        ChuuninFireballSpinner *end;
        ChuuninFireballSpinner *p;
        int available = verticesEnd - vertices;
        int perCard = 6;

        if (available < node->count * perCard) {
            node->count = available / perCard;
            if (node->count == 0) {
                continue;
            }
        }
        first = (ChuuninFireballSpinner *)node->data + node->first;
        end = first + node->count;
        p = first;

        do {
            float size;
            unsigned int alpha;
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
                alpha = LerpInt(p->alpha, 0, p->age) << 24;
                color = (p->color & 0xFFFFFF) | alpha;
                size = LerpFloat(&p->startSize, &p->endSize, p->age);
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
                DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(0, &p->pos,
                    PAR_GetSystemMaterial__Fi(group->system), size, size, color, p->angle, 0, 0.0f, 1.0f, 0.0f, 1.0f);
                if (p->age < 0.25f) {
                    float end = 0.0f;
                    float glowSize = LerpFloat(&p->startSize, &end, p->age * 4.0f);
                    unsigned int glowColor = (p->glowColor & 0xFFFFFF) | alpha;

                    DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&p->pos, PAR_GetSystemMaterial__Fi(group->system),
                        glowSize, glowSize, glowColor, 0, 0.0f, 0);
                }
                Add(&p->pos, &p->velocity);
            }
        next:
            p++;
        } while (p != end);
        node->count = end - first;
        node->first = first - (ChuuninFireballSpinner *)node->data;
    }
    return 0;
}
