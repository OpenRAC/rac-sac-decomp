/* FIRECRACKER_Emit__FP29FIRECRACKER_SortedTrailTroupePC4VEC3T1PC7MATRIX3P28FIRECRACKER_SortedTrailActor -- 1156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the glow, sparks, streaks and fire smoke of a firecracker trail
 * between two points. A missing actor is created first, with random start
 * phases; each phase keeps the fraction of a particle left for the next call.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0F04C8.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 MATRIX3;

typedef struct TrailConfig {
    float minLength;       /* 0x00 */
    float sparkRate;       /* 0x04 */
    float sparkSize[4];    /* 0x08 */
    char sparkConfig[0x28]; /* 0x18 */
    float sparkStep;       /* 0x40 */
    float streakRate;      /* 0x44 */
    float streakSize[4];   /* 0x48 */
    char streakConfig[0x2C]; /* 0x58 */
    float streakStep;      /* 0x84 */
    float smokeRate;       /* 0x88 */
    float smokeRadius[2];  /* 0x8C */
    char pad_94[4];
    char smokeConfig[0x38]; /* 0x98 */
    char smokeMotion[0x1C]; /* 0xD0 */
    float smokeStep;       /* 0xEC */
    char glowConfig[4];    /* 0xF0 */
} TrailConfig;

typedef struct FIRECRACKER_SortedTrailTroupe {
    char pad_00[0x1C];
    int sparkSystem;     /* 0x1C */
    int streakSystem;    /* 0x20 */
    int smokeSystem;     /* 0x24 */
    int glowSystem;      /* 0x28 */
    TrailConfig *config; /* 0x2C */
} FIRECRACKER_SortedTrailTroupe;

typedef struct FIRECRACKER_SortedTrailActor {
    char pad_00[4];
    unsigned char field_04; /* 0x04 */
    char pad_05[3];
    float sparkPhase;  /* 0x08 */
    float streakPhase; /* 0x0C */
    float smokePhase;  /* 0x10 */
} FIRECRACKER_SortedTrailActor;

typedef struct GlowParticle {
    float scale;  /* 0x00 */
    VEC3 pos;     /* 0x04 */
    char *config; /* 0x10 */
} GlowParticle;

typedef struct SparkSprite_FasterSweptSphereEmitter {
    VEC3 start;            /* 0x00 */
    VEC3 end;              /* 0x0C */
    float size[4];         /* 0x18 */
    const MATRIX3 *matrix; /* 0x28 */
    const char *config;    /* 0x2C */
} SparkSprite_FasterSweptSphereEmitter;

typedef struct STREAK_SweptSphereEmitter {
    VEC3 start;            /* 0x00 */
    VEC3 end;              /* 0x0C */
    float size[4];         /* 0x18 */
    float angleMin;        /* 0x28 */
    float angleMax;        /* 0x2C */
    const MATRIX3 *matrix; /* 0x30 */
    const char *config;    /* 0x34 */
} STREAK_SweptSphereEmitter;

typedef struct FIRESMOKETRAIL_SweptSphereEmitter {
    VEC3 start;         /* 0x00 */
    VEC3 end;           /* 0x0C */
    float radiusStart;  /* 0x18 */
    float radiusEnd;    /* 0x1C */
    const char *config; /* 0x20 */
    const char *motion; /* 0x24 */
} FIRESMOKETRAIL_SweptSphereEmitter;

extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern float floorf(float x);
extern FIRECRACKER_SortedTrailActor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, FIRECRACKER_SortedTrailTroupe *troupe,
                                                                     int wanted);
extern GlowParticle *PAR_Emit__FPiii(int *count, int system, int wanted);
extern void EmitParticles__FiPC36SparkSprite_FasterSweptSphereEmitteriff(
    int system, const SparkSprite_FasterSweptSphereEmitter *emitter, int count, float first, float step);
extern void EmitParticles__FiPC25STREAK_SweptSphereEmitteriff(int system, const STREAK_SweptSphereEmitter *emitter,
                                                              int count, float first, float step);
extern void FIRESMOKETRAIL_EmitParticlesInSweptSphere__FiPC33FIRESMOKETRAIL_SweptSphereEmitteriff(
    int system, const FIRESMOKETRAIL_SweptSphereEmitter *emitter, int count, float first, float step);

static __inline__ float Random(void)
{
    return (float)rand() * 4.6566129e-10f;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Distance(const VEC3 *a, const VEC3 *b)
{
    float x = b->x - a->x;
    float y = b->y - a->y;
    float z = b->z - a->z;

    return Sqrt(x * x + y * y + z * z);
}

/* The larger of two values, without a branch. */
static __inline__ float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

FIRECRACKER_SortedTrailActor *
FIRECRACKER_Emit__FP29FIRECRACKER_SortedTrailTroupePC4VEC3T1PC7MATRIX3P28FIRECRACKER_SortedTrailActor(
    FIRECRACKER_SortedTrailTroupe *troupe, const VEC3 *start, const VEC3 *end, const MATRIX3 *matrix,
    FIRECRACKER_SortedTrailActor *actor)
{
    TrailConfig *config = troupe->config;
    int count;
    int glowCount;
    float length;
    float inverse;

    if (actor == 0) {
        actor = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, troupe, 1);
        if (count == 0) {
            return 0;
        }
        actor->sparkPhase = Random();
        actor->streakPhase = Random();
        actor->smokePhase = Random();
        actor->field_04 = 0;
    }
    length = Max(Distance(start, end), config->minLength);
    inverse = 1.0f / length;
    if (troupe->glowSystem != -1) {
        char *glowConfig = config->glowConfig;
        GlowParticle *glow = PAR_Emit__FPiii(&glowCount, troupe->glowSystem, 1);

        if (glowCount != 0) {
            glow->scale = 1.0f;
            glow->pos = *end;
            glow->config = glowConfig;
        }
    }
    {
        SparkSprite_FasterSweptSphereEmitter spark;
        float step = config->sparkStep * inverse;
        float amount = config->sparkRate * length;
        int system = troupe->sparkSystem;
        float phase;
        float total;
        float whole;

        spark.size[0] = config->sparkSize[0];
        spark.size[1] = config->sparkSize[1];
        spark.config = config->sparkConfig;
        spark.start = *start;
        spark.end = *end;
        spark.size[2] = config->sparkSize[2];
        spark.size[3] = config->sparkSize[3];
        spark.matrix = matrix;
        phase = actor->sparkPhase;
        total = phase + amount;
        whole = floorf(total);
        if (whole > 0.0f) {
            EmitParticles__FiPC36SparkSprite_FasterSweptSphereEmitteriff(system, &spark, (int)whole,
                                                                         (1.0f - phase) * step, step);
            actor->sparkPhase = total - whole;
        } else {
            actor->sparkPhase = total;
        }
    }
    {
        STREAK_SweptSphereEmitter streak;
        float step = config->streakStep * inverse;
        float amount = config->streakRate * length;
        int system = troupe->streakSystem;
        float phase;
        float total;
        float whole;

        streak.size[0] = config->streakSize[0];
        streak.size[1] = config->streakSize[1];
        streak.config = config->streakConfig;
        streak.start = *start;
        streak.end = *end;
        streak.size[2] = config->streakSize[2];
        streak.size[3] = config->streakSize[3];
        streak.angleMin = -3.1415927f;
        streak.angleMax = 3.1415927f;
        streak.matrix = matrix;
        phase = actor->streakPhase;
        total = phase + amount;
        whole = floorf(total);
        if (whole > 0.0f) {
            EmitParticles__FiPC25STREAK_SweptSphereEmitteriff(system, &streak, (int)whole, (1.0f - phase) * step, step);
            actor->streakPhase = total - whole;
        } else {
            actor->streakPhase = total;
        }
    }
    {
        FIRESMOKETRAIL_SweptSphereEmitter smoke;
        float step = config->smokeStep * inverse;
        float amount = config->smokeRate * length;
        int system = troupe->smokeSystem;
        float phase;
        float total;
        float whole;

        smoke.radiusStart = config->smokeRadius[0];
        smoke.radiusEnd = config->smokeRadius[1];
        smoke.config = config->smokeConfig;
        smoke.motion = config->smokeMotion;
        smoke.start = *start;
        smoke.end = *end;
        phase = actor->smokePhase;
        total = phase + amount;
        whole = floorf(total);
        if (whole > 0.0f) {
            FIRESMOKETRAIL_EmitParticlesInSweptSphere__FiPC33FIRESMOKETRAIL_SweptSphereEmitteriff(
                system, &smoke, (int)whole, (1.0f - phase) * step, step);
            actor->smokePhase = total - whole;
        } else {
            actor->smokePhase = total;
        }
    }
    return actor;
}
