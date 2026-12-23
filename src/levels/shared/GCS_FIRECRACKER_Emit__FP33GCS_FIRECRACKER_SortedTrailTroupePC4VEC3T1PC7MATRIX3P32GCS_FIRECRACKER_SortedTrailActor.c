/* GCS_FIRECRACKER_Emit__FP33GCS_FIRECRACKER_SortedTrailTroupePC4VEC3T1PC7MATRIX3P32GCS_FIRECRACKER_SortedTrailActor -- 1112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Extends a firecracker trail from one point to another: creates its actor if there is
 * none yet, then emits the flash, sparks, glints and smoke puffs due along the segment.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct GCS_FIRECRACKER_SortedTrailActor {
    char pad_00[0x4];
    unsigned char released; /* 0x04 */
    char pad_05[0x3];
    float sparkCount; /* 0x08 */
    float glintCount; /* 0x0C */
    float puffCount; /* 0x10 */
} GCS_FIRECRACKER_SortedTrailActor;

typedef struct TrailSparkConfig {
    float rate; /* 0x00 */
    float radius0; /* 0x04 */
    float radius1; /* 0x08 */
    float height0; /* 0x0C */
    float height1; /* 0x10 */
    char particle[0x30]; /* 0x14 */
    float timeStep; /* 0x44 */
} TrailSparkConfig;

typedef struct TrailGlintConfig {
    float rate; /* 0x00 */
    float radius0; /* 0x04 */
    float radius1; /* 0x08 */
    float height0; /* 0x0C */
    float height1; /* 0x10 */
    char particle[0x34]; /* 0x14 */
    float timeStep; /* 0x48 */
} TrailGlintConfig;

typedef struct TrailPuffConfig {
    float rate; /* 0x00 */
    float radius0; /* 0x04 */
    float radius1; /* 0x08 */
    char pad_0C[0x4];
    char particle[0x38]; /* 0x10 */
    char motion[0x24]; /* 0x48 */
    float timeStep; /* 0x6C */
} TrailPuffConfig;

typedef struct SortedTrailConfig {
    float minLength; /* 0x000 */
    TrailSparkConfig spark; /* 0x004 */
    TrailGlintConfig glint; /* 0x04C */
    TrailPuffConfig puff; /* 0x098 */
    char flare[0x4]; /* 0x108 */
} SortedTrailConfig;

typedef struct GCS_FIRECRACKER_SortedTrailTroupe {
    char pad_00[0x1C];
    int sparkSystem; /* 0x1C */
    int glintSystem; /* 0x20 */
    int puffSystem; /* 0x24 */
    int flashSystem; /* 0x28 */
    const SortedTrailConfig *config; /* 0x2C */
} GCS_FIRECRACKER_SortedTrailTroupe;

typedef struct FlashParticle {
    float time; /* 0x00 */
    VEC3 pos; /* 0x04 */
    const void *config; /* 0x10 */
} FlashParticle;

typedef struct SweptSphereEmitter {
    VEC3 start; /* 0x00 */
    VEC3 end; /* 0x0C */
    float radius0; /* 0x18 */
    float radius1; /* 0x1C */
    float height0; /* 0x20 */
    float height1; /* 0x24 */
    const MATRIX3 *matrix; /* 0x28 */
    const void *config; /* 0x2C */
} SweptSphereEmitter;

typedef struct SmokeSweptSphereEmitter {
    VEC3 start; /* 0x00 */
    VEC3 end; /* 0x0C */
    float radius0; /* 0x18 */
    float radius1; /* 0x1C */
    const void *config; /* 0x20 */
    const void *motion; /* 0x24 */
} SmokeSweptSphereEmitter;

extern int rand(void);
extern float sqrtf(float x);
extern float floorf(float x);
extern float fabsf(float x);
extern GCS_FIRECRACKER_SortedTrailActor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, GCS_FIRECRACKER_SortedTrailTroupe *troupe, int wanted);
extern FlashParticle *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void EmitParticles__FiPC28GCS_SPARK_SweptSphereEmitteriff(int system, const SweptSphereEmitter *emitter, int count, float time, float step);
extern void EmitParticles__FiPC29GCS_STREAK_SweptSphereEmitteriff(int system, const SweptSphereEmitter *emitter, int count, float time, float step);
extern void GCS_FIRESMOKETRAIL_EmitParticlesInSweptSphere__FiPC37GCS_FIRESMOKETRAIL_SweptSphereEmitteriff(int system, const SmokeSweptSphereEmitter *emitter, int count, float time, float step);

static __inline__ float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

static __inline__ float Distance(const VEC3 *a, const VEC3 *b)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float dz = b->z - a->z;

    return sqrtf(dx * dx + dy * dy + dz * dz);
}

static __inline__ void EmitSparks(float *pending, int system, const SweptSphereEmitter *emitter, float amount, float step)
{
    float previous = *pending;
    float total = previous + amount;
    float whole = floorf(total);

    if (whole > 0.0f) {
        EmitParticles__FiPC28GCS_SPARK_SweptSphereEmitteriff(system, emitter, (int)whole, (1.0f - previous) * step, step);
        *pending = total - whole;
    } else {
        *pending = total;
    }
}

static __inline__ void EmitStreaks(float *pending, int system, const SweptSphereEmitter *emitter, float amount, float step)
{
    float previous = *pending;
    float total = previous + amount;
    float whole = floorf(total);

    if (whole > 0.0f) {
        EmitParticles__FiPC29GCS_STREAK_SweptSphereEmitteriff(system, emitter, (int)whole, (1.0f - previous) * step, step);
        *pending = total - whole;
    } else {
        *pending = total;
    }
}

static __inline__ void EmitSmoke(float *pending, int system, const SmokeSweptSphereEmitter *emitter, float amount, float step)
{
    float previous = *pending;
    float total = previous + amount;
    float whole = floorf(total);

    if (whole > 0.0f) {
        GCS_FIRESMOKETRAIL_EmitParticlesInSweptSphere__FiPC37GCS_FIRESMOKETRAIL_SweptSphereEmitteriff(system, emitter, (int)whole, (1.0f - previous) * step, step);
        *pending = total - whole;
    } else {
        *pending = total;
    }
}

static __inline__ void EmitTrailSparks(GCS_FIRECRACKER_SortedTrailActor *actor, int system, const SortedTrailConfig *config, const VEC3 *start, const VEC3 *end, const MATRIX3 *matrix, float length, float invLength)
{
    SweptSphereEmitter emitter;
    float amount = config->spark.rate * length;
    float step = config->spark.timeStep * invLength;

    emitter.radius0 = config->spark.radius0;
    emitter.radius1 = config->spark.radius1;
    emitter.config = config->spark.particle;
    emitter.start = *start;
    emitter.end = *end;
    emitter.height0 = config->spark.height0;
    emitter.height1 = config->spark.height1;
    emitter.matrix = matrix;
    EmitSparks(&actor->sparkCount, system, &emitter, amount, step);
}

static __inline__ void EmitTrailGlints(GCS_FIRECRACKER_SortedTrailActor *actor, int system, const SortedTrailConfig *config, const VEC3 *start, const VEC3 *end, const MATRIX3 *matrix, float length, float invLength)
{
    SweptSphereEmitter emitter;
    float amount = config->glint.rate * length;
    float step = config->glint.timeStep * invLength;

    emitter.radius0 = config->glint.radius0;
    emitter.radius1 = config->glint.radius1;
    emitter.config = config->glint.particle;
    emitter.start = *start;
    emitter.end = *end;
    emitter.height0 = config->glint.height0;
    emitter.height1 = config->glint.height1;
    emitter.matrix = matrix;
    EmitStreaks(&actor->glintCount, system, &emitter, amount, step);
}

static __inline__ void EmitTrailPuffs(GCS_FIRECRACKER_SortedTrailActor *actor, int system, const SortedTrailConfig *config, const VEC3 *start, const VEC3 *end, float length, float invLength)
{
    SmokeSweptSphereEmitter emitter;
    float amount = config->puff.rate * length;
    float step = config->puff.timeStep * invLength;

    emitter.radius0 = config->puff.radius0;
    emitter.radius1 = config->puff.radius1;
    emitter.config = config->puff.particle;
    emitter.motion = config->puff.motion;
    emitter.start = *start;
    emitter.end = *end;
    EmitSmoke(&actor->puffCount, system, &emitter, amount, step);
}

static __inline__ void EmitFlash(int system, const VEC3 *pos, const void *config)
{
    int count;
    FlashParticle *flash = PAR_Emit__FPiii(&count, system, 1);

    if (count != 0) {
        flash->time = 1.0f;
        flash->pos = *pos;
        flash->config = config;
    }
}

GCS_FIRECRACKER_SortedTrailActor *GCS_FIRECRACKER_Emit__FP33GCS_FIRECRACKER_SortedTrailTroupePC4VEC3T1PC7MATRIX3P32GCS_FIRECRACKER_SortedTrailActor(GCS_FIRECRACKER_SortedTrailTroupe *self, const VEC3 *start, const VEC3 *end, const MATRIX3 *matrix, GCS_FIRECRACKER_SortedTrailActor *actor)
{
    const SortedTrailConfig *config = self->config;
    float length;
    float invLength;

    if (actor == 0) {
        int count;

        actor = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, self, 1);
        if (count == 0) {
            return 0;
        }
        actor->sparkCount = rand() * 4.656613e-10f;
        actor->glintCount = rand() * 4.656613e-10f;
        actor->puffCount = rand() * 4.656613e-10f;
        actor->released = 0;
    }
    length = Max(Distance(start, end), config->minLength);
    invLength = 1.0f / length;
    if (self->flashSystem != -1) {
        EmitFlash(self->flashSystem, end, config->flare);
    }
    EmitTrailSparks(actor, self->sparkSystem, config, start, end, matrix, length, invLength);
    EmitTrailGlints(actor, self->glintSystem, config, start, end, matrix, length, invLength);
    EmitTrailPuffs(actor, self->puffSystem, config, start, end, length, invLength);
    return actor;
}
