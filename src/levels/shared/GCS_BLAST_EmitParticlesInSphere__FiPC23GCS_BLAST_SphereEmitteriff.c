/* GCS_BLAST_EmitParticlesInSphere__FiPC23GCS_BLAST_SphereEmitteriff -- 976 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits blast particles at random between two radii of a sphere, each one with a random
 * direction, speed, size, life and texture cell.
 *
 * The original converts the whole number of the texture cell to a float and back before storing it;
 * the conversions are kept as the retail code performs them.
 *
 * Adapted from rac-sac-decomp src/levels/shared/BLAST_EmitParticlesInSphere__FiPC19BLAST_SphereEmitteriff.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GCS_BLAST_EmitterConfig {
    float sizeMin;                          /* 0x00 */
    float sizeMax;                          /* 0x04 */
    float lifeMin;                          /* 0x08 */
    float lifeMax;                          /* 0x0C */
    float speedMin;                         /* 0x10 */
    float speedMax;                         /* 0x14 */
    unsigned int color;                     /* 0x18 */
} GCS_BLAST_EmitterConfig;

typedef struct GCS_BLAST_SphereEmitter {
    VEC3 center;                            /* 0x00 */
    float radiusMin;                        /* 0x0C */
    float radiusMax;                        /* 0x10 */
    const GCS_BLAST_EmitterConfig *config;  /* 0x14 */
    const struct GCS_BLAST_GroupConfig *group;  /* 0x18 */
} GCS_BLAST_SphereEmitter;

typedef struct GCS_BLAST_Particle {
    float life;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    float size;                             /* 0x20 */
    unsigned int color;                     /* 0x24 */
    unsigned char cell;                     /* 0x28 */
    char pad_29[3];
    const struct GCS_BLAST_GroupConfig *group;  /* 0x2C */
} GCS_BLAST_Particle;

extern int rand(void);
extern float sqrtf(float x);
extern float cosf(float x);
extern GCS_BLAST_Particle *PAR_Emit__FPiii(int *count, int system, int wanted);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void GCS_BLAST_EmitParticlesInSphere__FiPC23GCS_BLAST_SphereEmitteriff(int system,
    const GCS_BLAST_SphereEmitter *emitter, int count, float time, float timeStep)
{
    int emitted;
    const GCS_BLAST_EmitterConfig *config = emitter->config;
    const struct GCS_BLAST_GroupConfig *group = emitter->group;
    float radiusMin = emitter->radiusMin;
    float radiusRange = (emitter->radiusMax - radiusMin) * (1.0f / 2147483648.0f);
    float sizeMin = config->sizeMin;
    float sizeRange = (config->sizeMax - sizeMin) * (1.0f / 2147483648.0f);
    float lifeMin = config->lifeMin;
    float lifeRange = (config->lifeMax - lifeMin) * (1.0f / 2147483648.0f);
    float speedMin = config->speedMin;
    float speedRange = (config->speedMax - speedMin) * (1.0f / 2147483648.0f);
    unsigned int color = config->color;
    float centerX = emitter->center.x;
    float centerY = emitter->center.y;
    float centerZ = emitter->center.z;
    float seed = rand();

    while (count > 0) {
        GCS_BLAST_Particle *particles = PAR_Emit__FPiii(&emitted, system, count);
        GCS_BLAST_Particle *p;
        GCS_BLAST_Particle *last;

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
            float next = rand();
            float size, life, speed, radius, z, angle, cosine, sine, ring, x, y, rate, cell;
            float px, py, pz, vx, vy, vz;

            z = r3 * (2.0f * (1.0f / 2147483648.0f)) + -1.0f;
            angle = r4 * (6.2831855f * (1.0f / 2147483648.0f)) + -3.1415927f;
            cell = (int)(next * (64.0f * (1.0f / 2147483648.0f))) & 63;
            radius = radiusMin + radiusRange * seed;
            seed = next;
            size = sizeMin + sizeRange * r0;
            life = lifeMin + lifeRange * r1;
            speed = speedMin + speedRange * r2;
            cosine = cosf(angle);
            sine = sqrtf(1.0f - cosine * cosine);
            if (angle < 0.0f) {
                sine = -sine;
            }
            ring = sqrtf(1.0f - z * z);
            x = cosine * ring;
            y = sine * ring;
            rate = 1.0f / life;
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
            p->cell = cell;
            p->group = group;
        }
        count -= emitted;
    }
}
