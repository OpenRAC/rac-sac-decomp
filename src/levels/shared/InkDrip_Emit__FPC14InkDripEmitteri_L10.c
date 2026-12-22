/* InkDrip_Emit__FPC14InkDripEmitteri -- 920 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the ink drip particles for the given emitter, using the module's shared particle handle and no time offset. The second routine updates and draws the particles of the system declared next in the module.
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
    DRAW_RenderContext *render;             /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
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

extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, int unused, float u0, float u1, float v0, float v1);

/* The view values that the particle loops keep in local variables. */
#define LOAD_VIEW(view) \
    limitX = (view)->limitX; \
    limitY = (view)->limitY; \
    scaleX = (view)->scaleX; \
    scaleY = (view)->scaleY; \
    m00 = (view)->m[0][0]; \
    m01 = (view)->m[0][1]; \
    m03 = (view)->m[0][3]; \
    m10 = (view)->m[1][0]; \
    m11 = (view)->m[1][1]; \
    m13 = (view)->m[1][3]; \
    m20 = (view)->m[2][0]; \
    m21 = (view)->m[2][1]; \
    m23 = (view)->m[2][3]; \
    m30 = (view)->m[3][0]; \
    m31 = (view)->m[3][1]; \
    m33 = (view)->m[3][3]


struct InkDripEmitter;
extern int D_L10_0026F78C;
extern void EmitParticles__FiPC14InkDripEmitteriff(int system, const struct InkDripEmitter *emitter, int count, float time, float timeStep);

void InkDrip_Emit__FPC14InkDripEmitteri(const struct InkDripEmitter *emitter, int count)
{
    EmitParticles__FiPC14InkDripEmitteriff(D_L10_0026F78C, emitter, count, 0.0f, 0.0f);
}

/* A drip that leaves its starting point along a straight line and fades in size. */
typedef struct DripParticle {
    float life;                             /* 0x00 */
    float decay;                            /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 velocity;                          /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float size;                             /* 0x24 */
} DripParticle;

static int func_L10_14D188(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *view;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *node;

    view = context->render;
    LOAD_VIEW(view);
    for (node = group->next; node != group; node = node->next) {
        DripParticle *p = (DripParticle *)node->data + node->first;
        DripParticle *end = p + node->count;

        do {
            float life = p->life;
            float px, py, pz, half;
            float x, y, w, inv, screenX, screenY, sx, sy, extentX, extentY;
            VEC3 pos;
            unsigned int color;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            px = p->pos.x + p->velocity.x * life;
            py = p->pos.y + p->velocity.y * life;
            pz = p->pos.z + p->velocity.z * life;
            half = p->size * (2.5f * life + -1.5625f * life * life);
            p->life = life - p->decay;
            /* Skip the card when it is behind the camera or completely off screen. */
            do {
                x = px * m00 + py * m10 + pz * m20 + m30;
                y = px * m01 + py * m11 + pz * m21 + m31;
                w = px * m03 + py * m13 + pz * m23 + m33;
                if (w < 0.1f) goto next;
                inv = 1.0f / w;
                screenX = x * inv;
                screenY = y * inv;
                sx = scaleX * (half * inv);
                sy = scaleY * (half * inv);
                extentX = fabsf(screenX) - sx;
                extentY = fabsf(screenY) - sy;
                if (limitX < extentX) goto next;
                if (limitY < extentY) goto next;
            } while (0);
            color = p->color;
            pos.x = px;
            pos.y = py;
            pos.z = pz;
            DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                half, half, color, 0, 0.0f, 1.0f, 0.0f, 1.0f);
next:
            p++;
        } while (p != end);
        node->count = end - ((DripParticle *)node->data + node->first);
    }
    return 0;
}
