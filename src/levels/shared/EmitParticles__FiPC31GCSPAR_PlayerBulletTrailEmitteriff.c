/* EmitParticles__FiPC31GCSPAR_PlayerBulletTrailEmitteriff -- 932 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a given number of exhaust particles spread over the path that a
 * nozzle made between the last and the current frame. The start and end
 * points are the two nozzle positions moved along their directions by the
 * offset from the settings. Position and direction are interpolated from the
 * first time fraction in equal steps. Every particle gets a velocity of the
 * set speed against the direction, a position moved back by that velocity,
 * its settings and its remaining life, which falls with every step.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_124968.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x10];
    float speed;
    char pad14[8];
    float offset;
    float rate;
} Config;

typedef struct {
    Vec3 position;
    Vec3 previous;
    Vec3 direction;
    Vec3 previous_direction;
    const Config *config;
} Emitter;

typedef struct {
    float life;
    Vec3 position;
    Vec3 velocity;
    const Config *config;
} Particle;

extern float sqrtf(float x);
extern Particle *PAR_Emit__FPiii(int *emitted, int *pool, int count);

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *out, float amount, const Vec3 *v)
{
    out->x = amount * v->x;
    out->y = amount * v->y;
    out->z = amount * v->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float amount)
{
    out->x = a->x + b->x * amount;
    out->y = a->y + b->y * amount;
    out->z = a->z + b->z * amount;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ unsigned char SetLength(Vec3 *out, const Vec3 *v, float length)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (squared < 9.5367431640625e-07f) {
        return 0;
    }
    scale = length / Sqrt(squared);
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
    return 1;
}

void EmitParticles__FiPC31GCSPAR_PlayerBulletTrailEmitteriff(int *pool, const Emitter *emitter, int count, float first, float step)
{
    const Config *config = emitter->config;
    float speed = config->speed;
    float offset = config->offset;
    float rate = config->rate;
    float life = 1.0f - first * rate;
    float life_step = step * rate;
    Vec3 start;
    Vec3 end;
    Vec3 move;
    Vec3 turn;
    Vec3 move_step;
    Vec3 turn_step;
    Vec3 position;
    Vec3 direction;

    AddScaled(&start, &emitter->position, &emitter->direction, offset);
    AddScaled(&end, &emitter->previous, &emitter->previous_direction, offset);
    Subtract(&move, &end, &start);
    Subtract(&turn, &emitter->previous_direction, &emitter->direction);
    Scale(&move_step, step, &move);
    Scale(&turn_step, step, &turn);
    AddScaled(&position, &start, &move, first);
    AddScaled(&direction, &emitter->direction, &turn, first);
    while (count > 0) {
        int emitted;
        Particle *block = PAR_Emit__FPiii(&emitted, pool, count);
        Particle *particle;
        Particle *last;

        if (emitted == 0) {
            break;
        }
        particle = block;
        last = particle + emitted;
        do {
            if (!SetLength(&particle->velocity, &direction, -speed)) {
                Scale(&particle->velocity, -speed, &emitter->previous_direction);
            }
            Subtract(&particle->position, &position, &particle->velocity);
            particle->life = life;
            particle->config = config;
            life -= life_step;
            Add(&position, &position, &move_step);
            Add(&direction, &direction, &turn_step);
            particle++;
        } while (particle != last);
        count -= emitted;
    }
}
