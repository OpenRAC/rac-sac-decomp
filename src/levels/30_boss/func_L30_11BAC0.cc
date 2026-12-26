/* func_L30_11BAC0 -- 1300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Update and drawing of the Mootator spinners, turning cards that fly off, fall and fade. A
 * spinner that waits is drawn too. The sine and the cosine of one angle are computed twice,
 * as in the retail code. The block around the count-down of the life changes no operation;
 * without it the compiler reads the color of the card a second time.
 */

typedef struct { float x, y, z; } VEC3;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[4][4];                       /* 0x40 */
    char pad_80[0x40];
    VEC3 front;                             /* 0xC0 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    const DRAW_RenderContext *render;       /* 0x00 */
} PAR_UpdateAndTesselateContext;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

/* A turning card that is thrown away from its start point. */
typedef struct Spinner {
    VEC3 position;                          /* 0x00 */
    VEC3 velocity;                          /* 0x0C */
    float step;                             /* 0x18 */
    float angle;                            /* 0x1C */
    float spin;                             /* 0x20 */
    float size;                             /* 0x24 */
    float gravity;                          /* 0x28 */
    float delay;                            /* 0x2C */
    float life;                             /* 0x30 */
    float fadeRate;                         /* 0x34 */
    unsigned int color;                     /* 0x38 */
} Spinner;

extern "C" const VEC3 G_UpVector;
extern "C" float sinf(float x);
extern "C" float cosf(float x);
extern "C" float fabsf(float x);
extern "C" unsigned int PAR_GetSystemMaterial__Fi(int system);
extern "C" void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(const DRAW_RenderContext *render,
    const VEC3 *position, unsigned int material, float halfWidth, float halfHeight, unsigned int color, float angle,
    int unused, float u0, float u1, float v0, float v1);

static __inline__ float Interpolate(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *direction, float scale)
{
    v->x += direction->x * scale;
    v->y += direction->y * scale;
    v->z += direction->z * scale;
}

static __inline__ unsigned int GetAlpha(unsigned int color)
{
    return (color >> 24) & 0xFF;
}

static __inline__ unsigned int SetAlpha(unsigned int color, int alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

extern "C" int func_L30_11BAC0(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render = context->render;
    float limitX = render->limitX, limitY = render->limitY;
    float scaleX = render->scaleX, scaleY = render->scaleY;
    float m00 = render->m[0][0], m01 = render->m[0][1], m03 = render->m[0][3];
    float m10 = render->m[1][0], m11 = render->m[1][1], m13 = render->m[1][3];
    float m20 = render->m[2][0], m21 = render->m[2][1], m23 = render->m[2][3];
    float m30 = render->m[3][0], m31 = render->m[3][1], m33 = render->m[3][3];
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        Spinner *first = (Spinner *)block->data + block->first;
        Spinner *end = first + block->count;
        Spinner *p = first;

        do {
            unsigned int color;

            color = p->color;
            p->delay -= 1.0f;
            if (p->delay <= 0.0f) {
                do { p->life -= 1.0f; } while (0);
                if (p->life <= 0.0f) {
                    if (p == first) {
                        first++;
                        p++;
                    } else {
                        *p = *--end;
                    }
                    continue;
                }
                color = SetAlpha(p->color, (int)Interpolate(0.0f, GetAlpha(p->color), p->life * p->fadeRate));
            }
            AddScaled(&p->position, &p->velocity, p->step);
            AddScaled(&p->velocity, &G_UpVector, -p->gravity);
            p->angle += p->spin;
            /* Skip the card when it is behind the camera or completely off screen. */
            do {
                float x = p->position.x * m00 + p->position.y * m10 + p->position.z * m20 + m30;
                float y = p->position.x * m01 + p->position.y * m11 + p->position.z * m21 + m31;
                float w = p->position.x * m03 + p->position.y * m13 + p->position.z * m23 + m33;
                float inv, screenX, screenY, cosX, sinY, sinX, cosY, extentX, extentY;

                if (w < 0.1f)
                    goto next;
                inv = 1.0f / w;
                screenX = x * inv;
                screenY = y * inv;
                cosX = cosf(p->angle) * (scaleX * (p->size * inv));
                sinY = sinf(p->angle) * (scaleY * (p->size * inv));
                sinX = sinf(p->angle) * (scaleX * (p->size * inv));
                cosY = cosf(p->angle) * (scaleY * (p->size * inv));
                extentX = fabsf(screenX) - fabsf(cosX) - fabsf(sinX);
                extentY = fabsf(screenY) - fabsf(sinY) - fabsf(cosY);
                if (limitX < extentX) goto next;
                if (limitY < extentY) goto next;
            } while (0);
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(0, &p->position, PAR_GetSystemMaterial__Fi(group->system), p->size, p->size, color, p->angle, 0, 0.0f, 1.0f, 0.0f, 1.0f);
        next:
            p++;
        } while (p != end);
        block->count = end - first;
        block->first = first - (Spinner *)block->data;
    }
    return 0;
}
