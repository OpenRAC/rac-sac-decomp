/* func_L10_14DAF8 -- 1320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits particles that fly in along the direction of a moving emitter and meet at
 * its path: each gets a random offset, size, life, speed and brightness.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct PAR_Group PAR_Group;

typedef struct EmitPoint {
    VEC3 pos;                               /* 0x00 */
    VEC3 dir;                               /* 0x0C */
} EmitPoint;

typedef struct EmitPath {
    const EmitPoint *start;                 /* 0x00 */
    const EmitPoint *end;                   /* 0x04 */
} EmitPath;

typedef struct EmitConfig {
    float brightMin;                        /* 0x00 */
    char pad_04[4];
    unsigned int color;                     /* 0x08 */
    float brightRange;                      /* 0x0C */
} EmitConfig;

typedef struct Particle {
    float life;                             /* 0x00 */
    float rate;                             /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 vel;                               /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float size;                             /* 0x24 */
} Particle;

extern int rand(void);
extern float sqrtf(float x);
extern Particle *PAR_Emit__FPiP9PAR_Groupi(int *count, PAR_Group *group, int wanted);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void func_L10_14DAF8(PAR_Group *group, int count, const EmitPath *path, const EmitConfig *config, float time,
    float timeStep, float offsetMin, float offsetRange, float sizeMin, float sizeRange, float lifeMin,
    float lifeRange, float speedMin, float speedRange)
{
    int emitted;
    float brightMin = config->brightMin;
    float brightRange = config->brightRange;
    float red = config->color & 0xFF;
    float green = (config->color >> 8) & 0xFF;
    float blue = (config->color >> 16) & 0xFF;
    unsigned int alpha = config->color >> 24;
    float t = time;
    float startX = path->start->pos.x;
    float startY = path->start->pos.y;
    float startZ = path->start->pos.z;
    float sweepX = path->end->pos.x - startX;
    float sweepY = path->end->pos.y - startY;
    float sweepZ = path->end->pos.z - startZ;
    float dirX = path->start->dir.x;
    float dirY = path->start->dir.y;
    float dirZ = path->start->dir.z;
    float turnX = path->end->dir.x - dirX;
    float turnY = path->end->dir.y - dirY;
    float turnZ = path->end->dir.z - dirZ;
    float seed = rand();

    while (count > 0) {
        Particle *particles = PAR_Emit__FPiP9PAR_Groupi(&emitted, group, count);
        Particle *p;
        Particle *last;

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
            float offsetX, offsetY, offsetZ, size, life, speed, bright, rate;
            float x, y, z, lengthSq, normalX, normalY, normalZ, px, py, pz, vx, vy, vz;

            offsetX = offsetMin + offsetRange * seed;
            offsetY = offsetMin + offsetRange * r0;
            offsetZ = offsetMin + offsetRange * r1;
            size = sizeMin + sizeRange * r2;
            life = lifeMin + lifeRange * r3;
            speed = speedMin + speedRange * r4;
            bright = brightMin + brightRange * next;
            seed = next;
            x = dirX + turnX * t;
            y = dirY + turnY * t;
            z = dirZ + turnZ * t;
            lengthSq = x * x + y * y + z * z;
            if (lengthSq > 9.53674316e-07f) {
                float inv = 1.0f / sqrtf(lengthSq);

                normalX = x * inv;
                normalY = y * inv;
                normalZ = z * inv;
            } else {
                normalX = dirX;
                normalY = dirY;
                normalZ = dirZ;
            }
            p->size = size;
            rate = 1.0f / life;
            px = startX + offsetX + sweepX * t;
            py = startY + offsetY + sweepY * t;
            pz = startZ + offsetZ + sweepZ * t;
            vx = normalX * speed + sweepX;
            vy = normalY * speed + sweepY;
            vz = normalZ * speed + sweepZ;
            vx *= life;
            vy *= life;
            vz *= life;
            p->rate = rate;
            SetVec3(&p->pos, px + vx, py + vy, pz + vz);
            SetVec3(&p->vel, -vx, -vy, -vz);
            p->life = 1.0f - (1.0f - t) * rate;
            p->color = (alpha << 24) | ((int)(bright * blue) << 16) | ((int)(bright * green) << 8) | (int)(bright * red);
            t += timeStep;
        }
        count -= emitted;
    }
}
