/* BLAST_EmitParticlesInSphere__FiPC19BLAST_SphereEmitteriff -- 1704 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits blast particles at random between two radii of a sphere, each one with a
 * random direction, speed, size, brightness and texture orientation. As in the retail
 * code, the table of texture corners is built and then copied before its use, and the
 * speed scale is applied to the life range but not to the speed range.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct BLAST_EmitterConfig {
    float sizeMin;                          /* 0x00 */
    float sizeMax;                          /* 0x04 */
    float lifeMin;                          /* 0x08 */
    float lifeMax;                          /* 0x0C */
    float speedMin;                         /* 0x10 */
    float speedMax;                         /* 0x14 */
    unsigned int color;                     /* 0x18 */
    float shadeMin;                         /* 0x1C */
    float shadeMax;                         /* 0x20 */
    float sizeRange;                        /* 0x24 */
    float lifeRange;                        /* 0x28 */
    float speedRange;                       /* 0x2C */
    float shadeRange;                       /* 0x30 */
} BLAST_EmitterConfig;

typedef struct BLAST_GroupConfig {
    char pad_00[0x14];
    int row;                                /* 0x14 */
    int rowShift;                           /* 0x18 */
} BLAST_GroupConfig;

typedef struct BLAST_SphereEmitter {
    VEC3 center;                            /* 0x00 */
    float radiusMin;                        /* 0x0C */
    float radiusMax;                        /* 0x10 */
    float sizeScale;                        /* 0x14 */
    float speedScale;                       /* 0x18 */
    const BLAST_EmitterConfig *config;      /* 0x1C */
    const BLAST_GroupConfig *group;         /* 0x20 */
} BLAST_SphereEmitter;

typedef struct BLAST_Particle {
    float life;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    float size;                             /* 0x20 */
    unsigned int color;                     /* 0x24 */
    unsigned int uv;                        /* 0x28 */
    const BLAST_GroupConfig *group;         /* 0x2C */
} BLAST_Particle;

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
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_GetTextureSize__FPiT0i(int *width, int *height, int texture);
extern BLAST_Particle *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Copies the eight pairs of a table at once. */
static __inline__ void CopyTable(void *to, const void *from)
{
    UVTable *table = to;
    const UVTable *cells = from;

    *table = *cells;
}

void BLAST_EmitParticlesInSphere__FiPC19BLAST_SphereEmitteriff(int system,
    const BLAST_SphereEmitter *emitter, int count, float time, float timeStep)
{
    UVPair cells[8];
    int width, height;
    int emitted;
    const BLAST_GroupConfig *group = emitter->group;
    const BLAST_EmitterConfig *config = emitter->config;
    float radiusMin = emitter->radiusMin;
    float radiusRange = (emitter->radiusMax - radiusMin) * (1.0f / 2147483648.0f);
    float sizeMin = config->sizeMin * emitter->sizeScale;
    float sizeRange = config->sizeRange * emitter->sizeScale;
    float lifeMin = config->lifeMin;
    float lifeRange = config->lifeRange * emitter->speedScale;
    float speedMin = config->speedMin * emitter->speedScale;
    float speedRange = config->speedRange;
    float shadeMin = config->shadeMin;
    float shadeRange = config->shadeRange;
    float red = config->color & 0xFF;
    float green = (config->color >> 8) & 0xFF;
    float blue = (config->color >> 16) & 0xFF;
    float centerX = emitter->center.x;
    float centerY = emitter->center.y;
    float centerZ = emitter->center.z;
    float seed;
    unsigned int w, half, top, bottom, rowHeight;

    DRAW_GetTextureSize__FPiT0i(&width, &height, PAR_GetSystemMaterial__Fi(system) >> 20);
    w = width;
    rowHeight = (height >> group->rowShift) << 16;
    top = rowHeight * group->row;
    bottom = top + rowHeight;
    half = w >> 1;
    {
        UVPair corners[8] = {{top, half | bottom}, {bottom, half | top}, {half | top, bottom}, {half | bottom, top},
            {half | top, w | bottom}, {half | bottom, w | top}, {w | top, half | bottom}, {w | bottom, half | top}};

        CopyTable(cells, corners);
        seed = rand();
        while (count > 0) {
            BLAST_Particle *particles = PAR_Emit__FPiii(&emitted, system, count);
            BLAST_Particle *p;
            BLAST_Particle *last;

            if (emitted == 0) {
                break;
            }
            last = particles + emitted;
            for (p = particles; p != last; p++) {
                float r0 = rand();
                float r1 = rand();
                float r2 = rand();
                float r3 = rand();
                float r4 = rand();
                float r5 = rand();
                float next = rand();
                float size, life, speed, radius, shade, z, angle, cosine, sine, ring, x, y, rate;
                float px, py, pz, vx, vy, vz;
                unsigned int color, uv;
                int cell;
                const UVPair *pair;

                z = r3 * (2.0f * (1.0f / 2147483648.0f)) + -1.0f;
                angle = r4 * (6.2831855f * (1.0f / 2147483648.0f)) + -3.1415927f;
                cell = (int)(next * (8.0f * (1.0f / 2147483648.0f))) & 7;
                radius = radiusMin + radiusRange * seed;
                seed = next;
                size = sizeMin + sizeRange * r0;
                life = lifeMin + lifeRange * r1;
                speed = speedMin + speedRange * r2;
                shade = shadeMin + shadeRange * r5;
                cosine = cosf(angle);
                sine = sqrtf(1.0f - cosine * cosine);
                if (angle < 0.0f) {
                    sine = -sine;
                }
                ring = sqrtf(1.0f - z * z);
                x = cosine * ring;
                y = sine * ring;
                rate = 1.0f / life;
                color = (int)(blue * shade) << 16 | (int)(green * shade) << 8 | (int)(red * shade);
                px = centerX + x * radius;
                py = centerY + y * radius;
                pz = centerZ + z * radius;
                vx = x * speed;
                vy = y * speed;
                vz = z * speed;
                p->life = 0.0f;
                p->rate = rate;
                SetVec3(&p->pos, px, py, pz);
                SetVec3(&p->vel, vx, vy, vz);
                p->size = size;
                p->color = color;
                p->group = group;
                pair = &cells[cell];
                uv = pair->first;
                uv |= pair->second << 2;
                p->uv = uv;
            }
            count -= emitted;
        }
    }
}
