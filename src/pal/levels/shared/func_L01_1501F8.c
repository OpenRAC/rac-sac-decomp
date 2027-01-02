/* func_L01_1501F8 -- 1284 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Ages every trail node of every instance and lets the living ones emit
 * chute, streak and smoke particles at rates that fall with their age.
 * Nodes whose time is up go back to the free list.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct ConeEmitter {
    VEC3 center;                            /* 0x00 */
    float radius0, radius1;                 /* 0x0C */
    VEC3 axis;                              /* 0x14 */
    float minCosine;                        /* 0x20, cosine of the half angle */
    const void *config;                     /* 0x24 */
} ConeEmitter;

typedef struct SphereEmitter {
    VEC3 center;                            /* 0x00 */
    float radius0, radius1;                 /* 0x0C */
    const void *config;                     /* 0x14 */
    const void *smokeConfig;                /* 0x18 */
} SphereEmitter;

typedef struct EmitterConfig {
    float life;                             /* 0x00 */
    float chuteRate;                        /* 0x04 */
    float chuteRadius0, chuteRadius1;       /* 0x08 */
    char chute[0x6C];                       /* 0x10 */
    float streakRate;                       /* 0x7C */
    float streakRadius0, streakRadius1;     /* 0x80 */
    char streak[0x2C];                      /* 0x88 */
    float sparkRate;                        /* 0xB4 */
    float sparkRadius0, sparkRadius1;       /* 0xB8 */
    char spark[0x2C];                       /* 0xC0 */
    float smokeRate;                        /* 0xEC */
    float smokeRadius0, smokeRadius1;       /* 0xF0 */
    char fire[0x38];                        /* 0xF8 */
    char smoke[4];                          /* 0x130 */
} EmitterConfig;

typedef struct Node {
    struct Node *next;                      /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    float time;                             /* 0x10 */
    float chuteCount;                       /* 0x14 */
    float streakCount;                      /* 0x18 */
    float sparkCount;                       /* 0x1C */
    float smokeCount;                       /* 0x20 */
    VEC3 axis;                              /* 0x24 */
    float minCosine;                        /* 0x30 */
} Node;

typedef struct NodePool {
    Node *used;                             /* 0x00 */
    Node *free;                             /* 0x04 */
} NodePool;

typedef struct Instance {
    struct Instance *next;                  /* 0x00 */
    char pad_04[8];
    NodePool *pool;                         /* 0x0C */
    int count;                              /* 0x10 */
} Instance;

typedef struct Manager {
    char pad_00[8];
    Instance *instances;                    /* 0x08 */
    char pad_0C[0x10];
    int chuteSystem;                        /* 0x1C */
    int streakSystem;                       /* 0x20 */
    int sparkSystem;                        /* 0x24 */
    int smokeSystem;                        /* 0x28 */
    const EmitterConfig *config;            /* 0x2C */
} Manager;

extern float floorf(float x);
extern void func_L01_150820(void *node);
extern void EmitParticles__FiPC17CHUTE_ConeEmitteriff(int system, const ConeEmitter *e, int wanted, float age, float step);
extern void EmitParticles__FiPC18STREAK_ConeEmitteriff(int system, const ConeEmitter *e, int wanted, float age, float step);
extern void FIRESMOKE_EmitParticlesInSphere__FiPC23FIRESMOKE_SphereEmitteriff(int system, const SphereEmitter *e, int wanted, float age, float step);

void func_L01_1501F8(Manager *self)
{
    ConeEmitter chute;
    ConeEmitter streak;
    ConeEmitter spark;
    SphereEmitter smoke;
    const EmitterConfig *config = self->config;
    int chuteSystem = self->chuteSystem;
    float chuteRate = config->chuteRate;
    float chuteStep = chuteSystem ? 1.0f / chuteRate : 0.0f;
    int streakSystem;
    float streakRate;
    float streakStep;
    int sparkSystem;
    float sparkRate;
    float sparkStep;
    int smokeSystem;
    float smokeRate;
    float smokeStep;
    float invLife;
    Instance *instance;

    chute.radius0 = config->chuteRadius0;
    chute.radius1 = config->chuteRadius1;
    chute.config = config->chute;

    streakSystem = self->streakSystem;
    streakRate = config->streakRate;
    streakStep = streakSystem ? 1.0f / streakRate : 0.0f;
    streak.radius0 = config->streakRadius0;
    streak.radius1 = config->streakRadius1;
    streak.config = config->streak;

    sparkSystem = self->sparkSystem;
    sparkRate = config->sparkRate;
    sparkStep = sparkSystem ? 1.0f / sparkRate : 0.0f;
    spark.radius0 = config->sparkRadius0;
    spark.radius1 = config->sparkRadius1;
    spark.config = config->spark;

    smokeSystem = self->smokeSystem;
    smokeRate = config->smokeRate;
    smokeStep = smokeSystem ? 1.0f / smokeRate : 0.0f;
    smoke.radius0 = config->smokeRadius0;
    smoke.radius1 = config->smokeRadius1;
    smoke.config = config->fire;
    smoke.smokeConfig = config->smoke;

    invLife = 1.0f / self->config->life;

    for (instance = self->instances; instance != 0; instance = instance->next) {
        NodePool *pool = instance->pool;
        int count = instance->count;
        Node **link = &pool->used;
        Node *node;
        Node *next;

        for (node = *link; node != 0; node = next) {
            next = node->next;

            node->time -= 1.0f / 25.0f;
            if (node->time > 0.0f) {
                float t = node->time * invLife;
                float invT = 1.0f / t;

                if (chuteSystem != 0) {
                    float step;
                    float start;
                    float total;
                    float whole;

                    chute.center = node->pos;
                    chute.axis = node->axis;
                    chute.minCosine = node->minCosine;
                    step = chuteStep * invT;
                    start = node->chuteCount;
                    total = start + chuteRate * t;
                    whole = floorf(total);
                    if (whole > 0.0f) {
                        EmitParticles__FiPC17CHUTE_ConeEmitteriff(chuteSystem, &chute, (int)whole, (1.0f - start) * step, step);
                        node->chuteCount = total - whole;
                    } else {
                        node->chuteCount = total;
                    }
                }
                if (streakSystem != 0) {
                    float step;
                    float start;
                    float total;
                    float whole;

                    streak.center = node->pos;
                    streak.axis = node->axis;
                    streak.minCosine = node->minCosine;
                    step = streakStep * invT;
                    start = node->streakCount;
                    total = start + streakRate * t;
                    whole = floorf(total);
                    if (whole > 0.0f) {
                        EmitParticles__FiPC18STREAK_ConeEmitteriff(streakSystem, &streak, (int)whole, (1.0f - start) * step, step);
                        node->streakCount = total - whole;
                    } else {
                        node->streakCount = total;
                    }
                }
                if (sparkSystem != 0) {
                    float step;
                    float start;
                    float total;
                    float whole;

                    spark.center = node->pos;
                    spark.axis = node->axis;
                    spark.minCosine = node->minCosine;
                    step = sparkStep * invT;
                    start = node->sparkCount;
                    total = start + sparkRate * t;
                    whole = floorf(total);
                    if (whole > 0.0f) {
                        EmitParticles__FiPC18STREAK_ConeEmitteriff(sparkSystem, &spark, (int)whole, (1.0f - start) * step, step);
                        node->sparkCount = total - whole;
                    } else {
                        node->sparkCount = total;
                    }
                }
                if (smokeSystem != 0) {
                    float step;
                    float start;
                    float total;
                    float whole;

                    smoke.center = node->pos;
                    step = smokeStep * invT;
                    start = node->smokeCount;
                    total = start + smokeRate * t;
                    whole = floorf(total);
                    if (whole > 0.0f) {
                        FIRESMOKE_EmitParticlesInSphere__FiPC23FIRESMOKE_SphereEmitteriff(smokeSystem, &smoke, (int)whole, (1.0f - start) * step, step);
                        node->smokeCount = total - whole;
                    } else {
                        node->smokeCount = total;
                    }
                }
            } else {
                func_L01_150820(node);
                count--;
                *link = next;
                node->next = pool->free;
                pool->free = node;
                continue;
            }
            link = &node->next;
        }
        instance->count = count;
    }
}
