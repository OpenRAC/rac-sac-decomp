/* GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SplashBuiltinIDPC4VEC3N21 -- 540 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a built-in splash: a cone of sparks, a cone of streaks and an oriented
 * flash, all from one point moved along the direction by the configured
 * offset. The number of sparks and of streaks is the rate of each cone times
 * the density of the configuration.
 *
 * Each cone goes through the emission step of the particle systems, which adds
 * the fraction left over from the last time and keeps the new one. A splash is
 * emitted once: the fraction starts at zero, the retail code still adds it to
 * the number, and nothing reads what is left.
 *
 * Ported from OpenRAC/rac5-sm-decomp,
 * src/levels/15_giant_clank_metalis/LEVEL_15_115318.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GCS_FIRECRACKER_SplashConfig {
    float density;                  /* 0x00 */
    float angle;                    /* 0x04 */
    float offset;                   /* 0x08 */
    float sparkRate;                /* 0x0C */
    float sparkField_10;            /* 0x10 */
    float sparkField_14;            /* 0x14 */
    char spark[0x30];               /* 0x18 */
    float sparkAge;                 /* 0x48 */
    float streakRate;               /* 0x4C */
    float streakField_50;           /* 0x50 */
    float streakField_54;           /* 0x54 */
    char streak[0x34];              /* 0x58 */
    float streakAge;                /* 0x8C */
    char flash[4];                  /* 0x90 */
} GCS_FIRECRACKER_SplashConfig;

typedef struct GCS_FIRECRACKER_SplashBuiltin {
    GCS_FIRECRACKER_SplashConfig *config; /* 0x00 */
    char pad_04[0x18];
} GCS_FIRECRACKER_SplashBuiltin;

typedef struct GCS_FIRECRACKER_Splash {
    int spark;                      /* 0x00 */
    int streak;                     /* 0x04 */
    int flash;                      /* 0x08 */
} GCS_FIRECRACKER_Splash;

typedef struct GCS_ConeEmitter {
    VEC3 pos;                       /* 0x00 */
    float field_0C;                 /* 0x0C */
    float field_10;                 /* 0x10 */
    VEC3 direction;                 /* 0x14 */
    float angle;                    /* 0x20 */
    const void *config;             /* 0x24 */
} GCS_ConeEmitter;

extern GCS_FIRECRACKER_SplashBuiltin D_L24_0035D040[];
extern GCS_FIRECRACKER_Splash g_gcs_firecracker_splash[];
extern float floorf(float x);

extern void EmitParticles__FiPC21GCS_SPARK_ConeEmitteriff(int system, const GCS_ConeEmitter *emitter, int count,
    float age, float step);

extern void EmitParticles__FiPC22GCS_STREAK_ConeEmitteriff(int system, const GCS_ConeEmitter *emitter, int count,
    float age, float step);

extern void FLASH_OrientedEmit__FiPC4VEC3N21PC19FLASH_EmitterConfig(int system, const VEC3 *pos, const VEC3 *direction,
    const VEC3 *up, const void *config);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* Emits the whole particles and keeps the fraction that is left. */
static __inline__ void EmitSparks(int system, const GCS_ConeEmitter *emitter, float *carry, float number, float age)
{
    float total = number + *carry;
    float count = floorf(total);

    if (count > 0.0f) {
        EmitParticles__FiPC21GCS_SPARK_ConeEmitteriff(system, emitter, (int)count, age, age);
        *carry = total - count;
    } else {
        *carry = total;
    }
}

/* The same for the streaks. */
static __inline__ void EmitStreaks(int system, const GCS_ConeEmitter *emitter, float *carry, float number, float age)
{
    float total = number + *carry;
    float count = floorf(total);

    if (count > 0.0f) {
        EmitParticles__FiPC22GCS_STREAK_ConeEmitteriff(system, emitter, (int)count, age, age);
        *carry = total - count;
    } else {
        *carry = total;
    }
}

void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SplashBuiltinIDPC4VEC3N21(int id, const VEC3 *pos, const VEC3 *up,
    const VEC3 *direction)
{
    VEC3 origin;
    GCS_ConeEmitter emitter;
    const GCS_FIRECRACKER_SplashConfig *config = D_L24_0035D040[id].config;
    const GCS_FIRECRACKER_Splash *splash = &g_gcs_firecracker_splash[id];
    float density = config->density;

    AddScaled(&origin, pos, direction, config->offset);
    {
        int system = splash->spark;
        float carry = 0.0f;

        emitter.field_0C = config->sparkField_10;
        emitter.field_10 = config->sparkField_14;
        emitter.config = config->spark;
        emitter.pos = origin;
        emitter.direction = *direction;
        emitter.angle = config->angle;
        EmitSparks(system, &emitter, &carry, config->sparkRate * density, config->sparkAge);
    }
    {
        int system = splash->streak;
        float carry = 0.0f;

        emitter.field_0C = config->streakField_50;
        emitter.field_10 = config->streakField_54;
        emitter.config = config->streak;
        emitter.pos = origin;
        emitter.direction = *direction;
        emitter.angle = config->angle;
        EmitStreaks(system, &emitter, &carry, config->streakRate * density, config->streakAge);
    }
    FLASH_OrientedEmit__FiPC4VEC3N21PC19FLASH_EmitterConfig(splash->flash, &origin, direction, up, config->flash);
}
