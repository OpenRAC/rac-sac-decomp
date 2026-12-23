/* func_L05_0E4A28 -- 3140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the laser bolts of a troupe: every live bolt leaves smoke rings along
 * its path, emits sparks at its head, shows two spinning flares there and adds
 * a camera facing ribbon to the mesh written at the end of the vertex buffer.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct MATRIX3 { VEC3 up, left, back; } MATRIX3;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x8C];
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

/* The point emitters start from. */
typedef struct GENPAR_PointVolume {
    VEC3 center;                            /* 0x00 */
} GENPAR_PointVolume;

struct GENPAR_QwarkBlasterSmokeRingConfig;

/* A smoke ring and the place it starts from. */
typedef struct SmokeRingEmitter {
    const struct GENPAR_QwarkBlasterSmokeRingConfig *config; /* 0x00 */
    const GENPAR_PointVolume *volume;       /* 0x04 */
} SmokeRingEmitter;

typedef struct STREAK_SweptSphereEmitter {
    VEC3 start;                             /* 0x00 */
    VEC3 end;                               /* 0x0C */
    float radius0, radius1;                 /* 0x18 */
    float height0, height1;                 /* 0x20 */
    float turn0, turn1;                     /* 0x28 */
    const MATRIX3 *mtx;                     /* 0x30 */
    const void *config;                     /* 0x34 */
} STREAK_SweptSphereEmitter;

typedef struct BoltConfig {
    char pad_00[4];
    float speed;                            /* 0x04 */
    char pad_08[0x2C];
    float tailStart;                        /* 0x34 */
    float tailRate;                         /* 0x38 */
    char pad_3C[0x20];
    float sweepTime;                        /* 0x5C */
    char pad_60[0x28];
    unsigned int flareColor;                /* 0x88 */
    float flareSize;                        /* 0x8C */
    char pad_90[0x14];
    float stretch;                          /* 0xA4 */
    float tailWidth;                        /* 0xA8 */
    float headWidth;                        /* 0xAC */
    float texLength;                        /* 0xB0 */
    float texScroll;                        /* 0xB4 */
    unsigned int color;                     /* 0xB8 */
    char pad_BC[8];
    const struct GENPAR_QwarkBlasterSmokeRingConfig *ringConfig; /* 0xC4 */
    float ringSpacing;                      /* 0xC8 */
    char pad_CC[8];
    const void *sparkConfig;                /* 0xD4 */
    float sparkRate;                        /* 0xD8 */
    float sparkRadius0, sparkRadius1;       /* 0xDC */
    float sparkHeight0, sparkHeight1;       /* 0xE4 */
    float fadeRate;                         /* 0xEC */
} BoltConfig;

/* A flare angle and the turn it makes every frame. */
typedef struct Spin {
    float cosA, sinA;                       /* 0x00 */
    float cosStep, sinStep;                 /* 0x08 */
} Spin;

typedef struct Bolt {
    float age;                              /* 0x00 */
    float life;                             /* 0x04 */
    char pad_08[8];
    VEC3 pos;                               /* 0x10 */
    VEC3 dir;                               /* 0x1C */
    char pad_28[0xC];
    float ringDist;                         /* 0x34 */
    Spin spin[2];                           /* 0x38 */
    float scroll;                           /* 0x58 */
    float sparks;                           /* 0x5C */
} Bolt;

typedef struct BoltBlock {
    struct BoltBlock *next;                 /* 0x00 */
    char pad_04[8];
    Bolt *bolts;                            /* 0x0C */
    int count;                              /* 0x10 */
} BoltBlock;

typedef struct BoltTroupe {
    char pad_00[8];
    BoltBlock *blocks;                      /* 0x08 */
    char pad_0C[0x10];
    const BoltConfig *config;               /* 0x1C */
    char pad_20[0x1C];
    unsigned int flareMaterial;             /* 0x3C */
    unsigned int ribbonMaterial;            /* 0x40 */
    int ringSystem;                         /* 0x44 */
    int sparkSystem;                        /* 0x48 */
} BoltTroupe;

typedef struct MeshVertex {
    float v[4];                             /* 0x00 */
} MeshVertex;

typedef struct RibbonVertex {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    float x, y, z;                          /* 0x08 */
} RibbonVertex;

typedef struct VEC4 {
    float x, y, z, w;
} __attribute__((aligned(16))) VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

extern MATRIX4 g_cam_worldMat;
extern float fabsf(float x);
extern float floorf(float x);
extern float sqrtf(float x);
extern void DRAW_AlignVertexBuffer__Fi(int size);
extern void DRAW_AlignVertexBufferEnd__Fi(int size);
extern MeshVertex *DRAW_GetVertexBuffer__Fv(void);
extern RibbonVertex *DRAW_GetVertexBufferEnd__Fv(void);
extern void DRAW_PushMesh__FiUii(int count, unsigned int material, int prim);
extern void DRAW_PushMeshEnd__FiUii(int count, unsigned int material, int prim);
extern const DRAW_RenderContext *DRAW_GetRenderContext__Fb(int offscreen);
extern int TEXMGR_GetWidth__FUi(unsigned int tex);
extern int TEXMGR_GetHeight__FUi(unsigned int tex);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void GENPAR_QwarkBlasterSmokeRingEmit__FiPC34GENPAR_QwarkBlasterSmokeRingConfigPC18GENPAR_PointVolumeiff(int system, const struct GENPAR_QwarkBlasterSmokeRingConfig *config, const GENPAR_PointVolume *volume, int wanted, float time, float timeStep);
extern void EmitParticles__FiPC25STREAK_SweptSphereEmitteriff(int system, const STREAK_SweptSphereEmitter *e, int wanted, float age, float step);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused, float u0, float u1, float v0, float v1);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Turns the matrix so that its last axis points against the direction and returns it. */
static __inline__ const MATRIX3 *FaceAway(MATRIX3 *mtx, const VEC3 *dir)
{
    mtx->back.x = -dir->x;
    mtx->back.y = -dir->y;
    mtx->back.z = -dir->z;
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&mtx->up, &mtx->left, &mtx->back);
    return mtx;
}

static __inline__ void AddScaled(VEC3 *dst, float x, float y, float z, const VEC3 *dir, float scale)
{
    dst->x = x + dir->x * scale;
    dst->y = y + dir->y * scale;
    dst->z = z + dir->z * scale;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

static __inline__ float TimeSince(const float *start, float time, float least)
{
    float passed = time - *start;

    return *Max(&least, &passed);
}

static __inline__ float InvSqrt(float a)
{
    return 1.0f / sqrtf(a);
}

static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ float Positive(float a)
{
    return (a + fabsf(a)) * 0.5f;
}

static __inline__ void EmitRing(int system, const SmokeRingEmitter *e, int wanted, float time, float step)
{
    GENPAR_QwarkBlasterSmokeRingEmit__FiPC34GENPAR_QwarkBlasterSmokeRingConfigPC18GENPAR_PointVolumeiff(system, e->config, e->volume, wanted, time, step);
}

/* Emits the whole particles due this frame and keeps the fraction. */
static __inline__ void EmitSparks(int system, const STREAK_SweptSphereEmitter *e, float rate, float *accum)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float before = *accum;
    float total = before + rate;
    float whole = floorf(total);

    if (whole > 0.0f) {
        EmitParticles__FiPC25STREAK_SweptSphereEmitteriff(system, e, (int)whole, (1.0f - before) * step, step);
        *accum = total - whole;
    } else {
        *accum = total;
    }
}

#define PUT_VERTEX(v, st, rgba, px, py, pz) \
    do { \
        RibbonVertex *vertex = (v); \
        vertex->uv = (st); \
        vertex->color = (rgba); \
        vertex->x = (px); \
        vertex->y = (py); \
        vertex->z = (pz); \
    } while (0)

/* Advances a texture offset that wraps at the limit. */
static __inline__ void Wrap(float *offset, float limit)
{
    if (*offset > limit) {
        *offset -= limit;
    }
}

/* Leaves for the label when the card is behind the camera or completely off screen. */
#define CULL_CARD(label) \
    do { \
        if (w < 0.1f) goto label; \
        inv = 1.0f / w; \
        sx = scaleX * (size * inv); \
        sy = scaleY * (size * inv); \
        cosX = cosA * sx; \
        sinX = sinA * sx; \
        sinY = sinA * sy; \
        cosY = cosA * sy; \
        extentX = fabsf(x * inv) - fabsf(cosX) - fabsf(sinX); \
        extentY = fabsf(y * inv) - fabsf(sinY) - fabsf(cosY); \
        if (limitX < extentX) goto label; \
        if (limitY < extentY) goto label; \
    } while (0)

/* Writes the two ends of the ribbon; the first and the last vertex are doubled to join the strips. */
#define PUT_RIBBON() \
    do { \
        color = config->color; \
        dark = color & 0xFFFFFF; \
        u0 = (int)(bolt->scroll * 32768.0f) << 16; \
        u1 = (int)((bolt->scroll + config->texLength + (1.0f - fade)) * 32768.0f) << 16; \
        u0Edge = u0 | 0x8000; \
        u1Edge = u1 | 0x8000; \
        end -= 6; \
        PUT_VERTEX(end + 0, u0, dark, a0x, a0y, a0z); \
        PUT_VERTEX(end + 1, u0, dark, a0x, a0y, a0z); \
        PUT_VERTEX(end + 2, u0Edge, dark, a1x, a1y, a1z); \
        PUT_VERTEX(end + 3, u1, color, b0x, b0y, b0z); \
        PUT_VERTEX(end + 4, u1Edge, color, b1x, b1y, b1z); \
        PUT_VERTEX(end + 5, u1Edge, color, b1x, b1y, b1z); \
    } while (0)

void func_L05_0E4A28(BoltTroupe *self)
{
    const BoltConfig *config = self->config;
    MeshVertex *start;
    RibbonVertex *end;
    const DRAW_RenderContext *render;
    const MATRIX4 *camera;
    float speed;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    unsigned int tex, texW, texH;
    BoltBlock *block;
    int count;
    float ax, ay, az, bx, by, bz;
    float eyeAX, eyeAY, eyeAZ, eyeBX, eyeBY, eyeBZ;
    float sideAX, sideAY, sideAZ, sideBX, sideBY, sideBZ, lenA, lenB, scaleA, scaleB;
    float offAX, offAY, offAZ, offBX, offBY, offBZ;

    DRAW_AlignVertexBuffer__Fi(4);
    start = DRAW_GetVertexBuffer__Fv();
    DRAW_AlignVertexBufferEnd__Fi(4);
    end = DRAW_GetVertexBufferEnd__Fv();
    speed = config->speed;
    render = DRAW_GetRenderContext__Fb(0);
    camera = &g_cam_worldMat;
    limitX = render->limitX;
    limitY = render->limitY;
    scaleX = render->scaleX;
    scaleY = render->scaleY;
    m00 = render->m[0][0];
    m01 = render->m[0][1];
    m03 = render->m[0][3];
    m10 = render->m[1][0];
    m11 = render->m[1][1];
    m13 = render->m[1][3];
    m20 = render->m[2][0];
    m21 = render->m[2][1];
    m23 = render->m[2][3];
    m30 = render->m[3][0];
    m31 = render->m[3][1];
    m33 = render->m[3][3];
    tex = self->flareMaterial >> 20;
    texW = TEXMGR_GetWidth__FUi(tex);
    texH = TEXMGR_GetHeight__FUi(tex);

    for (block = self->blocks; block != 0; block = block->next) {
        Bolt *bolt;
        Bolt *last;

        if ((char *)end - (char *)start < block->count * 0x138) {
            break;
        }
        bolt = block->bolts;
        last = bolt + block->count;
        for (; bolt != last; bolt++) {
            float age = bolt->age;
            float life = bolt->life;
            float tailTime = config->tailStart + config->tailRate * age;
            float posX = bolt->pos.x;
            float posY = bolt->pos.y;
            float posZ = bolt->pos.z;
            float dirX = bolt->dir.x;
            float dirY = bolt->dir.y;
            float dirZ = bolt->dir.z;
            float time, fade, dist, next, headX, headY, headZ;

            if (age < life) {
                time = age;
                fade = 1.0f;
            } else {
                time = life;
                fade = Positive(1.0f - (age - time) * config->fadeRate);
            }
            dist = time * speed;

            for (next = bolt->ringDist + config->ringSpacing; next <= dist; next = bolt->ringDist + config->ringSpacing) {
                float ringX, ringY, ringZ;

                bolt->ringDist = next;
                ringX = posX + dirX * next;
                ringY = posY + dirY * next;
                ringZ = posZ + dirZ * next;
                {
                    GENPAR_PointVolume volume = { { ringX, ringY, ringZ } };
                    SmokeRingEmitter ring;

                    ring.volume = &volume;
                    ring.config = config->ringConfig;
                    EmitRing(self->ringSystem, &ring, 1, 0.0f, 0.0f);
                }
            }

            headX = posX + dirX * dist;
            headY = posY + dirY * dist;
            headZ = posZ + dirZ * dist;
            {
                MATRIX3 mtx;
                STREAK_SweptSphereEmitter sparks;
                const MATRIX3 *axes;
                float back;

                axes = FaceAway(&mtx, &bolt->dir);
                SetVec3(&sparks.end, headX, headY, headZ);
                back = TimeSince(&self->config->sweepTime, time, 0.0f) * speed;
                AddScaled(&sparks.start, headX, headY, headZ, &bolt->dir, back);
                sparks.mtx = axes;
                sparks.turn0 = -3.1415927f;
                sparks.turn1 = 3.1415927f;
                sparks.config = config->sparkConfig;
                sparks.radius0 = config->sparkRadius0;
                sparks.radius1 = config->sparkRadius1;
                sparks.height0 = config->sparkHeight0;
                sparks.height1 = config->sparkHeight1;
                EmitSparks(self->sparkSystem, &sparks, config->sparkRate, &bolt->sparks);
            }
            {
                float size = config->flareSize * sqrtf(fade);
                float x = headX * m00 + headY * m10 + headZ * m20 + m30;
                float y = headX * m01 + headY * m11 + headZ * m21 + m31;
                float w = headX * m03 + headY * m13 + headZ * m23 + m33;
                int i;

                for (i = 0; i < 2; i++) {
                    Spin *spin = &bolt->spin[i];
                    float ss = spin->sinStep;
                    float cs = spin->cosStep;
                    float c = spin->cosA;
                    float s = spin->sinA;
                    float cosA = cs * c - ss * s;
                    float sinA = cs * s + ss * c;
                    float inv, sx, sy, cosX, sinX, sinY, cosY, extentX, extentY;

                    spin->sinA = sinA;
                    spin->cosA = cosA;
                    CULL_CARD(ribbon);
                    {
                        VEC3 pos;
                        unsigned int color = config->flareColor;

                        SetVec3(&pos, headX, headY, headZ);
                        DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos, self->flareMaterial, size, size, color, cosA, sinA, 0,
                            0.0f / (float)(unsigned int)TEXMGR_GetWidth__FUi(tex),
                            (float)texW / (float)(unsigned int)TEXMGR_GetWidth__FUi(tex),
                            0.0f / (float)(unsigned int)TEXMGR_GetHeight__FUi(tex),
                            (float)texH / (float)(unsigned int)TEXMGR_GetHeight__FUi(tex));
                    }
                }
            }
        ribbon:
            {
                float back = Positive(age - tailTime) * speed;
                float reach = time * speed;
                float grow = (reach - back) * config->stretch;
                float front = MinFloat(reach + grow, bolt->life * speed);
                float camX = camera->pos.x;
                float camY = camera->pos.y;
                float camZ = camera->pos.z;
                float tailWidth = config->tailWidth;
                float headWidth = config->headWidth;
                float a0x, a0y, a0z, a1x, a1y, a1z, b0x, b0y, b0z, b1x, b1y, b1z;
                unsigned int color, dark, u0, u1, u0Edge, u1Edge;

                back += grow;
                ax = posX + dirX * back;
                ay = posY + dirY * back;
                az = posZ + dirZ * back;
                bx = posX + dirX * front;
                by = posY + dirY * front;
                bz = posZ + dirZ * front;
                do {
                    eyeAX = ax - camX;
                    eyeAY = ay - camY;
                    eyeAZ = az - camZ;
                    sideAX = eyeAY * dirZ - eyeAZ * dirY;
                    sideAY = eyeAZ * dirX - eyeAX * dirZ;
                    sideAZ = eyeAX * dirY - eyeAY * dirX;
                    lenA = sideAX * sideAX + sideAY * sideAY + sideAZ * sideAZ;
                    if (lenA < 9.5367432e-07f) goto next;
                    eyeBX = bx - camX;
                    eyeBY = by - camY;
                    eyeBZ = bz - camZ;
                    sideBX = eyeBY * dirZ - eyeBZ * dirY;
                    sideBY = eyeBZ * dirX - eyeBX * dirZ;
                    sideBZ = eyeBX * dirY - eyeBY * dirX;
                    lenB = sideBX * sideBX + sideBY * sideBY + sideBZ * sideBZ;
                    if (lenB < 9.5367432e-07f) goto next;
                    scaleA = tailWidth * InvSqrt(lenA);
                    offAX = sideAX * scaleA;
                    offAY = sideAY * scaleA;
                    offAZ = sideAZ * scaleA;
                    scaleB = headWidth * InvSqrt(lenB);
                    offBX = sideBX * scaleB;
                    offBY = sideBY * scaleB;
                    offBZ = sideBZ * scaleB;
                    a0x = ax - offAX;
                    a0y = ay - offAY;
                    a0z = az - offAZ;
                    a1x = ax + offAX;
                    a1y = ay + offAY;
                    a1z = az + offAZ;
                    b0x = bx - offBX;
                    b0y = by - offBY;
                    b0z = bz - offBZ;
                    b1x = bx + offBX;
                    b1y = by + offBY;
                    b1z = bz + offBZ;
                } while (0);
                bolt->scroll += config->texScroll;
                Wrap(&bolt->scroll, 1.0f);
                PUT_RIBBON();
            }
        next: ;
        }
    }

    count = start - DRAW_GetVertexBuffer__Fv();
    if (count != 0) {
        DRAW_PushMesh__FiUii(count, self->flareMaterial, 6);
    }
    count = DRAW_GetVertexBufferEnd__Fv() - end;
    if (count != 0) {
        DRAW_PushMeshEnd__FiUii(count, self->ribbonMaterial, 6);
    }
}
