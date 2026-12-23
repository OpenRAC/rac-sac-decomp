/* FIRESMOKE_EmitParticlesInCylinder__FiPC25FIRESMOKE_CylinderEmitteriff -- 4212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits fire and smoke puffs at random around a segment, each one with a random
 * direction, speed, size and lighting. The second function moves the puffs for one
 * frame and draws each one as two cards, the fire and the smoke.
 * Adapted from rac-sac-decomp src/levels/shared/FIRESMOKETRAIL_EmitParticlesInSweptSphere__FiPC33FIRESMOKETRAIL_SweptSphereEmitteriff_L03.c.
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

typedef struct FireSmokeConfig {
    float sizeMin;                          /* 0x00 */
    float sizeMax;                          /* 0x04 */
    float lifeMin;                          /* 0x08 */
    float lifeMax;                          /* 0x0C */
    float speedMin;                         /* 0x10 */
    float speedMax;                         /* 0x14 */
    float opacity;                          /* 0x18 */
    float ambient;                          /* 0x1C */
    float darkest;                          /* 0x20 */
    float diffuse;                          /* 0x24 */
    unsigned int color;                     /* 0x28 */
    VEC3 light;                             /* 0x2C */
} FireSmokeConfig;

/* How the puffs move, grow and fade. */
typedef struct FireSmokeMotion {
    float lift;                             /* 0x00 */
    float drag;                             /* 0x04 */
    float fireStart;                        /* 0x08 */
    float fireEnd;                          /* 0x0C */
    float smokeStart;                       /* 0x10 */
    float smokeEnd;                         /* 0x14 */
    float fadeRate;                         /* 0x18 */
} FireSmokeMotion;

typedef struct FIRESMOKE_CylinderEmitter {
    VEC3 start;                             /* 0x00 */
    VEC3 end;                               /* 0x0C */
    float radius;                           /* 0x18 */
    const FireSmokeConfig *config;          /* 0x1C */
    const FireSmokeMotion *motion;          /* 0x20 */
} FIRESMOKE_CylinderEmitter;

typedef struct FireSmoke {
    float life;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    float size;                             /* 0x20 */
    unsigned int color;                     /* 0x24 */
    float glow;                             /* 0x28 */
    float smoke;                            /* 0x2C */
    unsigned int uv;                        /* 0x30 */
    const FireSmokeMotion *motion;          /* 0x34 */
} FireSmoke;

/* Two opposite texture corners, each packed as u | v << 16. */
typedef struct UVPair {
    unsigned int first;                     /* 0x00 */
    unsigned int second;                    /* 0x04 */
} UVPair;

typedef struct UVTable {
    UVPair pair[8];
} UVTable;

extern int rand(void);
extern float sqrtf(float x);
extern float cosf(float x);
extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_GetTextureSize__FPiT0i(int *width, int *height, int texture);
extern FireSmoke *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos,
    unsigned int material, float halfW, float halfH, unsigned int color, int index, float u0, float u1, float v0, float v1);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ float Distance(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return sqrtf(x * x + y * y + z * z);
}

/* Copies the eight pairs of a table at once. */
static __inline__ void CopyTable(void *to, const void *from)
{
    UVTable *table = to;
    const UVTable *cells = from;

    *table = *cells;
}

static __inline__ float Clamp(float x, float lo, float hi)
{
    float low = x + lo + fabsf(lo - x);
    return (low + hi - fabsf(hi - low)) * 0.25f;
}

static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(a - b)) * 0.5f;
}

/* The bits of a packed texture corner that lie inside the texture or on its far edge. */
static __inline__ unsigned int PackMask(unsigned int width, unsigned int height)
{
    unsigned int mask = width;

    mask |= width >> 1;
    mask |= height << 16;
    mask |= height << 15;
    return mask;
}

/* A grey colour with its opacity. */
static __inline__ unsigned int PackGray(int shade, int alpha)
{
    unsigned int color = alpha << 24;

    color |= shade << 16;
    color |= shade << 8;
    color |= shade;
    return color;
}

/* The two halves of a packed texture corner, as a fraction of the texture. */
#define CORNER_U(uv, context) ((float)((uv) & 0xFFFF) / (float)(context)->width)
#define CORNER_V(uv, context) ((float)(((uv) >> 16) & 0xFFFF) / (float)(context)->height)

void FIRESMOKE_EmitParticlesInCylinder__FiPC25FIRESMOKE_CylinderEmitteriff(int system,
    const FIRESMOKE_CylinderEmitter *emitter, int count, float time, float timeStep)
{
    UVPair first[8];
    int width, height;
    int emitted;
    const FireSmokeMotion *motion = emitter->motion;
    const FireSmokeConfig *config = emitter->config;
    float radiusRange = emitter->radius * (1.0f / 2147483648.0f);
    float sizeMin = config->sizeMin;
    float sizeRange = (config->sizeMax - config->sizeMin) * (1.0f / 2147483648.0f);
    float lifeMin = config->lifeMin;
    float lifeRange = (config->lifeMax - config->lifeMin) * (1.0f / 2147483648.0f);
    float speedMin = config->speedMin;
    float speedRange = (config->speedMax - config->speedMin) * (1.0f / 2147483648.0f);
    float darkRange = (0.0f - config->darkest) * (1.0f / 2147483648.0f);
    float length = Distance(&emitter->end, &emitter->start);
    float startX = emitter->start.x;
    float startY = emitter->start.y;
    float startZ = emitter->start.z;
    float invLength = 1.0f / length;
    float axisX = (emitter->end.x - startX) * invLength;
    float axisY = (emitter->end.y - startY) * invLength;
    float axisZ = (emitter->end.z - startZ) * invLength;
    float lightX = config->light.x;
    float lightY = config->light.y;
    float lightZ = config->light.z;
    unsigned int color = config->color;
    float opacity = config->opacity;
    float ambient = config->ambient;
    float diffuse = config->diffuse;
    float seed;
    unsigned int w, h, halfW, halfH;

    DRAW_GetTextureSize__FPiT0i(&width, &height, PAR_GetSystemMaterial__Fi(system) >> 20);
    w = width;
    h = height << 16;
    halfW = w >> 1;
    halfH = h >> 1;
    {
        UVPair firstCells[8] = {{0, halfW | halfH}, {halfH, halfW}, {halfW, halfH}, {halfW | halfH, 0},
            {halfW, w | halfH}, {halfW | halfH, w}, {w, halfW | halfH}, {w | halfH, halfW}};
        UVPair second[8];

        CopyTable(first, firstCells);
        {
            UVPair secondCells[8] = {{halfH, halfW | h}, {h, halfW | halfH}, {halfW | halfH, h}, {halfW | h, halfH},
                {halfW | halfH, w | h}, {halfW | h, w | halfH}, {w | halfH, halfW | h}, {w | h, halfW | halfH}};

            CopyTable(second, secondCells);
            seed = rand();
            while (count > 0) {
                FireSmoke *puffs = PAR_Emit__FPiii(&emitted, system, count);
                FireSmoke *p;
                FireSmoke *last;

                if (emitted == 0) {
                    break;
                }
                last = puffs + emitted;
                for (p = puffs; p != last; p++) {
                    float radius = radiusRange * seed;
                    float r0 = rand();
                    float r1 = rand();
                    float r2 = rand();
                    float r3 = rand();
                    float r4 = rand();
                    float r5 = rand();
                    float r6 = rand();
                    float next = rand();
                    float size, life, speed, shade, along, z, angle, cosine, sine, ring, x, y, rate;
                    float glow, smoke, light, px, py, pz, vx, vy, vz;
                    unsigned int uv;
                    int cell;
                    const UVPair *a, *b;

                    size = sizeMin + sizeRange * r0;
                    life = lifeMin + lifeRange * r1;
                    speed = speedMin + speedRange * r2;
                    shade = darkRange * r3 + 1.0f;
                    z = r4 * (2.0f * (1.0f / 2147483648.0f)) + -1.0f;
                    angle = r5 * (6.2831855f * (1.0f / 2147483648.0f)) + -3.1415927f;
                    cell = (int)(r6 * (64.0f * (1.0f / 2147483648.0f))) & 0x3F;
                    along = length * (next * (1.0f / 2147483648.0f));
                    seed = next;
                    cosine = cosf(angle);
                    sine = sqrtf(1.0f - cosine * cosine);
                    if (angle < 0.0f) {
                        sine = -sine;
                    }
                    ring = sqrtf(1.0f - z * z);
                    x = cosine * ring;
                    y = sine * ring;
                    rate = 1.0f / life;
                    smoke = opacity * 255.9f * shade;
                    light = (ambient + diffuse * -(lightX * x + lightY * y + lightZ * z)) * shade;
                    glow = Clamp(light, 0.0f, 2.0f) * 255.9f;
                    px = startX + axisX * along + x * radius;
                    py = startY + axisY * along + y * radius;
                    pz = startZ + axisZ * along + z * radius;
                    vx = x * speed;
                    vy = y * speed;
                    vz = z * speed;
                    p->life = 0.0f;
                    p->rate = rate;
                    SetVec3(&p->pos, px, py, pz);
                    SetVec3(&p->vel, vx, vy, vz);
                    p->size = size;
                    p->color = color;
                    smoke -= glow;
                    p->glow = glow;
                    p->smoke = smoke;
                    p->motion = motion;
                    a = &first[cell & 7];
                    b = &second[cell >> 3];
                    uv = a->first;
                    uv |= a->second << 2;
                    uv |= b->first << 4;
                    uv |= b->second << 6;
                    p->uv = uv;
                }
                count -= emitted;
            }
        }
    }
}

static void *FIRESMOKE_DrawPuffs(void *data, int unused, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render = context->render;
    unsigned int width = context->width;
    unsigned int height = context->height;
    unsigned int mask = PackMask(width, height);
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
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        FireSmoke *p = (FireSmoke *)block->data + block->first;
        FireSmoke *last = p + block->count;

        do {
            float life = p->life - p->rate;

            if (life < 0.0f) {
                *p = *--last;
            } else {
                const FireSmokeMotion *motion;
                float velX, velY, velZ, x, y, z, fireSize, smokeSize, fade, alpha;
                unsigned int uv, uv0, uv1, uv2, uv3, fireColor, smokeColor;
                int shade;
                VEC3 pos;

                p->life = life;
                motion = p->motion;
                velX = motion->drag * p->vel.x;
                velY = motion->drag * p->vel.y + motion->lift;
                velZ = motion->drag * p->vel.z;
                x = p->pos.x + velX;
                y = p->pos.y + velY;
                z = p->pos.z + velZ;
                SetVec3(&p->vel, velX, velY, velZ);
                SetVec3(&p->pos, x, y, z);
                fireSize = p->size * (motion->fireEnd + (motion->fireStart - motion->fireEnd) * life);
                smokeSize = p->size * (motion->smokeEnd + (motion->smokeStart - motion->smokeEnd) * life);
                /* Skip the puff when it is behind the camera or completely off screen. */
                do {
                    float screenX = x * m00 + y * m10 + z * m20 + m30;
                    float screenY = x * m01 + y * m11 + z * m21 + m31;
                    float w = x * m03 + y * m13 + z * m23 + m33;
                    float inv, cardX, cardY, fireExtent, smokeExtent, fireX, fireY, smokeX, smokeY;

                    if (w < 0.1f) {
                        goto next;
                    }
                    inv = 1.0f / w;
                    cardX = fabsf(screenX * inv);
                    cardY = fabsf(screenY * inv);
                    fireExtent = fireSize * inv;
                    smokeExtent = smokeSize * inv;
                    fireX = cardX - scaleX * fireExtent;
                    fireY = cardY - scaleY * fireExtent;
                    smokeX = cardX - scaleX * smokeExtent;
                    smokeY = cardY - scaleY * smokeExtent;
                    if (limitX < fireX || limitY < fireY || limitX < smokeX || limitY < smokeY) {
                        goto next;
                    }
                } while (0);
                fade = MinFloat(1.0f, life * motion->fadeRate);
                uv = p->uv;
                uv0 = uv & mask;
                uv1 = (uv >> 2) & mask;
                uv2 = (uv >> 4) & mask;
                uv3 = (uv >> 6) & mask;
                alpha = life * 255.9f * life;
                shade = (int)(p->glow + life * p->smoke);
                fireColor = p->color | ((int)alpha << 24);
                smokeColor = PackGray(shade, (int)((255.9f - alpha) * fade));
                SetVec3(&pos, x, y, z);
                DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                    fireSize, fireSize, fireColor, 0,
                    CORNER_U(uv0, context), CORNER_U(uv1, context), CORNER_V(uv0, context), CORNER_V(uv1, context));
                DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                    smokeSize, smokeSize, smokeColor, 0,
                    CORNER_U(uv2, context), CORNER_U(uv3, context), CORNER_V(uv2, context), CORNER_V(uv3, context));
next:
                p++;
            }
        } while (p != last);
        block->count = last - ((FireSmoke *)block->data + block->first);
    }
    return 0;
}
