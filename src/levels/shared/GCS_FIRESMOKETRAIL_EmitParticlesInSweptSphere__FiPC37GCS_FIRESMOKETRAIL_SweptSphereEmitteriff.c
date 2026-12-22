/* GCS_FIRESMOKETRAIL_EmitParticlesInSweptSphere__FiPC37GCS_FIRESMOKETRAIL_SweptSphereEmitteriff -- 2136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits fire and smoke puffs at random inside a sphere swept along a segment: each one gets a random
 * direction, speed, size and lighting.
 */

typedef struct { float x, y, z; } VEC3;
extern unsigned int PAR_GetSystemMaterial__Fi(int index);
extern void DRAW_GetTextureSize__FPiT0i(int *width, int *height, int texture);
extern int rand(void);
extern float sqrtf(float x);
extern float cosf(float x);
extern float fabsf(float x);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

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

typedef struct GCS_FIRESMOKETRAIL_SweptSphereEmitter {
    VEC3 start;                             /* 0x00 */
    VEC3 end;                               /* 0x0C */
    float radiusStart;                      /* 0x18 */
    float radiusEnd;                        /* 0x1C */
    const FireSmokeConfig *config;          /* 0x20 */
    const void *motion;                     /* 0x24 */
} GCS_FIRESMOKETRAIL_SweptSphereEmitter;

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
    const void *motion;                     /* 0x34 */
} FireSmoke;

/* Two opposite texture corners, each packed as u | v << 16. */
typedef struct UVPair {
    unsigned int first;                     /* 0x00 */
    unsigned int second;                    /* 0x04 */
} UVPair;

typedef struct UVTable {
    UVPair pair[8];
} UVTable;

extern FireSmoke *PAR_Emit__FPiii(int *count, int index, int wanted);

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

void GCS_FIRESMOKETRAIL_EmitParticlesInSweptSphere__FiPC37GCS_FIRESMOKETRAIL_SweptSphereEmitteriff(int index,
    const GCS_FIRESMOKETRAIL_SweptSphereEmitter *emitter, int count, float time, float timeStep)
{
    UVPair first[8];
    int width, height;
    int emitted;
    const FireSmokeConfig *config = emitter->config;
    float radiusMin = emitter->radiusStart;
    float radiusRange = (emitter->radiusEnd - emitter->radiusStart) * (1.0f / 2147483648.0f);
    float sizeMin = config->sizeMin;
    float sizeRange = (config->sizeMax - config->sizeMin) * (1.0f / 2147483648.0f);
    float lifeMin = config->lifeMin;
    float lifeRange = (config->lifeMax - config->lifeMin) * (1.0f / 2147483648.0f);
    float speedMin = config->speedMin;
    float speedRange = (config->speedMax - config->speedMin) * (1.0f / 2147483648.0f);
    float darkRange = (0.0f - config->darkest) * (1.0f / 2147483648.0f);
    unsigned int w, h, halfW, halfH;

    DRAW_GetTextureSize__FPiT0i(&width, &height, PAR_GetSystemMaterial__Fi(index) >> 20);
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
            {
                float startX = emitter->start.x;
                float startY = emitter->start.y;
                float startZ = emitter->start.z;
                float sweepX = emitter->end.x - startX;
                float sweepY = emitter->end.y - startY;
                float sweepZ = emitter->end.z - startZ;
                float lightX, lightY, lightZ, opacity, ambient, diffuse, seed;
                unsigned int color;

                lightX = config->light.x;
                lightY = config->light.y;
                lightZ = config->light.z;
                color = config->color;
                opacity = config->opacity;
                ambient = config->ambient;
                diffuse = config->diffuse;
                seed = rand();

                while (count > 0) {
                    FireSmoke *puffs = PAR_Emit__FPiii(&emitted, index, count);
                    FireSmoke *p;
                    FireSmoke *last;

                    if (emitted == 0) {
                        break;
                    }
                    last = puffs + emitted;
                    for (p = puffs; p != last; p++) {
                        float r0 = rand();
                        float r1 = rand();
                        float r2 = rand();
                        float r3 = rand();
                        float r4 = rand();
                        float r5 = rand();
                        float next = rand();
                        float radius, size, life, speed, shade, z, angle, cosine, sine, ring, x, y, rate;
                        float glow, smoke, light, px, py, pz, vx, vy, vz;
                        unsigned int uv;
                        int cell;
                        const UVPair *a, *b;

                        z = r4 * (2.0f * (1.0f / 2147483648.0f)) + -1.0f;
                        angle = r5 * (6.2831855f * (1.0f / 2147483648.0f)) + -3.1415927f;
                        cell = (int)(next * (64.0f * (1.0f / 2147483648.0f))) & 0x3F;
                        radius = radiusMin + radiusRange * seed;
                        seed = next;
                        size = sizeMin + sizeRange * r0;
                        life = lifeMin + lifeRange * r1;
                        speed = speedMin + speedRange * r2;
                        shade = darkRange * r3 + 1.0f;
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
                        px = startX + sweepX * time + x * radius;
                        py = startY + sweepY * time + y * radius;
                        pz = startZ + sweepZ * time + z * radius;
                        vx = x * speed;
                        vy = y * speed;
                        vz = z * speed;
                        p->life = 1.0f - time * rate;
                        p->rate = rate;
                        SetVec3(&p->pos, px, py, pz);
                        SetVec3(&p->vel, vx, vy, vz);
                        p->size = size;
                        p->color = color;
                        smoke -= glow;
                        p->glow = glow;
                        p->smoke = smoke;
                        time += timeStep;
                        a = &first[cell & 7];
                        b = &second[cell >> 3];
                        uv = a->first;
                        uv |= a->second << 2;
                        uv |= b->first << 4;
                        uv |= b->second << 6;
                        p->uv = uv;
                        p->motion = emitter->motion;
                    }
                    count -= emitted;
                }
            }
        }
    }
}
