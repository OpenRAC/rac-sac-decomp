/* LASERBOLTQWARK_Emit__FP21LASERBOLTQWARK_TroupePC4VEC3T1Ui -- 568 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires one of Qwark's laser bolts: starts the base bolt, then gives it a random
 * phase and size and two streaks with random headings that turn opposite ways.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Streak {
    float cosA, sinA;               /* 0x00 */
    float cosStep, sinStep;         /* 0x08 */
} Streak;

typedef struct LASERBOLTQWARK_Actor {
    char pad_00[0x34];
    float smokeTime;                /* 0x34 */
    Streak streak[2];               /* 0x38 */
    float unk_58;                   /* 0x58 */
    int unk_5C;                     /* 0x5C */
} LASERBOLTQWARK_Actor;

typedef struct LASERBOLTQWARK_Config {
    char pad_00[0x94];
    float spinMin;                  /* 0x94 */
    float spinMax;                  /* 0x98 */
    char pad_9C[0x2C];
    float smokeInterval;            /* 0xC8 */
} LASERBOLTQWARK_Config;

typedef struct LASERBOLTQWARK_Troupe {
    char pad_00[0x1C];
    const LASERBOLTQWARK_Config *config; /* 0x1C */
} LASERBOLTQWARK_Troupe;

extern LASERBOLTQWARK_Actor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *count, LASERBOLTQWARK_Troupe *troupe, int wanted);
extern void LASERBOLTBASE_ActorInit__FP19LASERBOLTBASE_ActorPC4VEC3T1PC20LASERBOLTBASE_ConfigUi(LASERBOLTQWARK_Actor *actor,
    const VEC3 *pos, const VEC3 *dir, const LASERBOLTQWARK_Config *config, unsigned int flags);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

/* A random number from 0 to 1; rand() goes up to 2^31. */
static __inline__ float RandomFloat(void)
{
    return (float)rand() * 4.6566128730773926e-10f;
}

static __inline__ float RandomUpTo(float limit)
{
    return limit * RandomFloat();
}

static __inline__ float RandomRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * RandomFloat();
}

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void SinCos(float *sine, float *cosine, float angle)
{
    float c = cosf(angle);

    *sine = SinFromCos(angle, c);
    *cosine = c;
}

void LASERBOLTQWARK_Emit__FP21LASERBOLTQWARK_TroupePC4VEC3T1Ui(LASERBOLTQWARK_Troupe *troupe, const VEC3 *pos, const VEC3 *dir, unsigned int flags)
{
    int count;
    LASERBOLTQWARK_Actor *actor;
    const LASERBOLTQWARK_Config *config;
    float angle;
    Streak *streak;
    int i;

    actor = ACTOR_Emit__FPiP12ACTOR_Troupei(&count, troupe, 1);
    if (count == 0)
        return;
    LASERBOLTBASE_ActorInit__FP19LASERBOLTBASE_ActorPC4VEC3T1PC20LASERBOLTBASE_ConfigUi(actor, pos, dir, troupe->config, flags);
    config = troupe->config;
    actor->smokeTime = RandomUpTo(config->smokeInterval);
    actor->unk_58 = RandomFloat();
    actor->unk_5C = 0;
    streak = actor->streak;
    for (i = 0; i < 2; i++, streak++) {
        angle = RandomRange(-3.14159265f, 3.14159265f);
        SinCos(&streak->sinA, &streak->cosA, angle);
        angle = RandomRange(config->spinMin, config->spinMax);
        if (i & 1)
            angle = -angle;
        SinCos(&streak->sinStep, &streak->cosStep, angle);
    }
}
