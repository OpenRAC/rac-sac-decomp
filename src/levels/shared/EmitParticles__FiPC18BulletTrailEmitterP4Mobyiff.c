/* EmitParticles__FiPC18BulletTrailEmitterP4Mobyiff -- 844 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks along a trail segment from a start fraction in fixed steps and emits
 * the wanted number of particles in batches. Each particle gets an age that
 * falls from one step to the next and a velocity against the interpolated
 * direction. It stops when no particle can be emitted.
 * The interpolated position is advanced as well, but its value is never read
 * for the particles.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/17_multiplayer_02/LEVEL_17_1608F8.c.
 */

typedef struct Moby Moby;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct TrailType {
    char pad_00[0x10];
    float speed;            /* 0x10 */
    char pad_14[0xC];
    float density;          /* 0x20 */
} TrailType;

typedef struct BulletTrailEmitter {
    VEC3 start;             /* 0x00 */
    VEC3 end;               /* 0x0C */
    VEC3 startDirection;    /* 0x18 */
    VEC3 endDirection;      /* 0x24 */
    TrailType *type;        /* 0x30 */
} BulletTrailEmitter;

typedef struct TrailParticle {
    float age;              /* 0x00 */
    VEC3 velocity;          /* 0x04 */
    Moby *moby;             /* 0x10 */
    TrailType *type;        /* 0x14 */
} TrailParticle;

extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern float sqrtf(float x);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, float k, const VEC3 *in)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ unsigned char SetLength(VEC3 *out, const VEC3 *in, float length)
{
    float square = in->x * in->x + in->y * in->y + in->z * in->z;
    float scale;

    if (square < 9.53674316e-07f)
        return 0;
    scale = length / sqrtf(square);
    Scale(out, scale, in);
    return 1;
}

void EmitParticles__FiPC18BulletTrailEmitterP4Mobyiff(int system, const BulletTrailEmitter *emitter, Moby *moby, int wanted, float t, float step)
{
    VEC3 start;
    VEC3 end;
    VEC3 delta;
    VEC3 turn;
    VEC3 deltaStep;
    VEC3 turnStep;
    VEC3 position;
    VEC3 direction;
    int count;
    TrailType *type = emitter->type;
    float speed = type->speed;
    float ageStep = step * type->density;
    float age = 1.0f - t * type->density;
    TrailParticle *particle;
    TrailParticle *first;
    TrailParticle *last;

    Copy(&start, &emitter->start);
    Copy(&end, &emitter->end);
    Subtract(&delta, &end, &start);
    Subtract(&turn, &emitter->endDirection, &emitter->startDirection);
    Scale(&deltaStep, step, &delta);
    Scale(&turnStep, step, &turn);
    AddScaled(&position, &start, &delta, t);
    AddScaled(&direction, &emitter->startDirection, &turn, t);
    while (wanted > 0) {
        first = PAR_Emit__FPiii(&count, system, wanted);
        if (count == 0)
            break;
        particle = first;
        last = first + count;
        do {
            if (!SetLength(&particle->velocity, &direction, -speed))
                Scale(&particle->velocity, -speed, &emitter->endDirection);
            particle->age = age;
            particle->type = type;
            particle->moby = moby;
            age -= ageStep;
            Add(&position, &position, &deltaStep);
            Add(&direction, &direction, &turnStep);
            particle++;
        } while (particle != last);
        wanted -= count;
    }
}
