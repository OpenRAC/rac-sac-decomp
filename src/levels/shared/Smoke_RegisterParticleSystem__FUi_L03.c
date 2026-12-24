/* Smoke_RegisterParticleSystem__FUi -- 1720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the particle system of the smoke with its own material and returns
 * its index. The second function ages the puffs of the next system for a frame:
 * it waits for their delay, drops the dead ones, fades, moves, turns and grows the others and
 * draws the visible ones as rotated 2D cards.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Smoke_RegisterParticleSystem__FUi_L01.c.
 */

typedef struct { float x, y, z; } VEC3;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x8C];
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

typedef struct PAR_Vertex { float x, y, z, w; } PAR_Vertex;

typedef void PAR_ClearFunc(PAR_Group *group);
typedef int PAR_UpdateAndTesselateFunc(void *vertices, int vertexCount, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context);

/* What a particle system is made of, as far as this unit needs it. */
typedef struct PAR_System {
    char pad_00[0x10];
    void (*translate)(PAR_Group *group, const VEC3 *offset);    /* 0x10 */
    char pad_14[0x0C];
} PAR_System;

extern unsigned int DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(unsigned int material, int prim);
extern unsigned int DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(unsigned int material, int format);
extern void PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(PAR_System *system,
    unsigned int material, PAR_UpdateAndTesselateFunc *update, int size, int first, int kind, PAR_ClearFunc *clear);
extern int PAR_RegisterSystem__FPC10PAR_System(const PAR_System *system);
extern void PAR_Translate__H1Z13SmokeParticle_P9PAR_GroupPC4VEC3_v(PAR_Group *group, const VEC3 *offset);
extern int D_L03_0017D8F0(void *vertices, int vertexCount, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context);

extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render,
    const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA,
    int unused, float u0, float u1, float v0, float v1);

int Smoke_RegisterParticleSystem__FUi(unsigned int material)
{
    PAR_System system;

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(&system,
        DRAW_SetMaterialPrimType__FUi13DRAW_PrimType(DRAW_SetMaterialVertFormat__FUi15DRAW_VertFormat(material, 10), 0),
        D_L03_0017D8F0, 0x54, 0, -1, 0);
    system.translate = PAR_Translate__H1Z13SmokeParticle_P9PAR_GroupPC4VEC3_v;
    return PAR_RegisterSystem__FPC10PAR_System(&system);
}

typedef struct PuffParticle {
    VEC3 pos;                               /* 0x00 */
    VEC3 velocity;                          /* 0x0C */
    float size;                             /* 0x18 */
    float gravity;                          /* 0x1C */
    float life;                             /* 0x20 */
    float fadeStart;                        /* 0x24 */
    float fadeStep;                         /* 0x28 */
    float cosA;                             /* 0x2C */
    float sinA;                             /* 0x30 */
    float stepSin;                          /* 0x34 */
    float stepCos;                          /* 0x38 */
    float growth;                           /* 0x3C */
    unsigned int color;                     /* 0x40 */
    float drag;                             /* 0x44 */
    float delay;                            /* 0x48 */
    int unk_4C;
} PuffParticle;

static __inline__ unsigned int AlphaOf(unsigned int color)
{
    return color >> 24;
}

static __inline__ void Add(VEC3 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

/* Ages, moves and draws the puffs of a group. */
static int func_L03_1802C0(void *vertices, int vertexCount, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render = context->render;
    unsigned int texWidth = context->width;
    unsigned int texHeight = context->height;
    PAR_Vertex *start = (PAR_Vertex *)vertices;
    PAR_Vertex *limit = start + vertexCount;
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
        PuffParticle *first, *end, *p;

        /* Every card takes six vertices. */
        if (limit - start < node->count * 6) {
            node->count = (limit - start) / 6;
            if (node->count == 0)
                continue;
        }
        first = (PuffParticle *)node->data + node->first;
        end = first + node->count;
        p = first;
        do {
            float px, py, pz, sine, cosine, size;
            float oldCos, oldSin, stepSin, stepCos;
            unsigned int color;

            /* The countdown goes on with the same puff until its delay has run out. */
            if (p->delay != 0.0f) {
                p->delay -= 1.0f;
                if (!(p->delay <= 0.0f))
                    continue;
                p->delay = 0.0f;
            }
            p->life -= 1.0f;
            if (p->life <= 0.0f) {
                if (p == first) {
                    first++;
                    p++;
                } else {
                    *p = *--end;
                }
                continue;
            } else {
                if (p->life < p->fadeStart) {
                    float alpha = (float)AlphaOf(p->color) - p->fadeStep;
                    unsigned int old = p->color;

                    if (alpha < 0.0f)
                        alpha = 0.0f;
                    p->color = ((unsigned int)alpha << 24) | (old & 0xFFFFFF);
                }
                Add(&p->pos, &p->velocity);
                p->velocity.y -= p->gravity;
                p->velocity.x *= p->drag;
                p->velocity.z *= p->drag;
                if (p->velocity.y > 0.0f)
                    p->velocity.y *= p->drag;
                oldCos = p->cosA;
                oldSin = p->sinA;
                stepSin = p->stepSin;
                stepCos = p->stepCos;
                cosine = stepCos * oldCos - stepSin * oldSin;
                sine = stepCos * oldSin + stepSin * oldCos;
                p->sinA = sine;
                p->cosA = cosine;
                size = p->size + p->growth;
                p->size = size;
                px = p->pos.x;
                py = p->pos.y;
                pz = p->pos.z;
                color = p->color;
                /* Skip the card when it is behind the camera or completely off screen. */
                do {
                    float x = px * m00 + py * m10 + pz * m20 + m30;
                    float y = px * m01 + py * m11 + pz * m21 + m31;
                    float w = px * m03 + py * m13 + pz * m23 + m33;
                    float inv, half, cosX, sinX, sinY, cosY, extentX, extentY;

                    if (w < 0.1f) goto next;
                    inv = 1.0f / w;
                    half = size * inv;
                    cosX = cosine * (scaleX * half);
                    sinX = sine * (scaleX * half);
                    sinY = sine * (scaleY * half);
                    cosY = cosine * (scaleY * half);
                    extentX = fabsf(x * inv) - fabsf(cosX) - fabsf(sinX);
                    extentY = fabsf(y * inv) - fabsf(sinY) - fabsf(cosY);
                    if (limitX < extentX) goto next;
                    if (limitY < extentY) goto next;
                } while (0);
                {
                    VEC3 pos;

                    pos.x = px;
                    pos.y = py;
                    pos.z = pz;
                    DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos,
                        PAR_GetSystemMaterial__Fi(group->system), size, size, color, cosine, sine, 0,
                        0.0f / (float)context->width, (float)texWidth / (float)context->width,
                        0.0f / (float)context->height, (float)texHeight / (float)context->height);
                }
            }
        next:
            p++;
        } while (p != end);
        node->count = end - first;
        node->first = first - (PuffParticle *)node->data;
    }
    return 0;
}
