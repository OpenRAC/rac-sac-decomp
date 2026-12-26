/* GCSPAR_EnemyBoltUpdateOnly__FP9PAR_Group -- 1188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the enemies' bolts, removes the expired ones, damages the player's
 * ship where one hits it, and drives the sound of bolts flying close by.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GCS_HitInfo {
    int unk_00;                     /* 0x00 */
} GCS_HitInfo;

typedef struct EnemyBoltConfig {
    char pad_00[0xC];
    float reach;                    /* 0x0C */
    char pad_10[0x18];
    GCS_HitInfo hitInfo;            /* 0x28 */
    char pad_2C[0x4];
    float decay;                    /* 0x30 */
    char pad_34[0x28];
    float length;                   /* 0x5C */
} EnemyBoltConfig;

typedef struct EnemyBolt {
    float life;                     /* 0x00 */
    float hit;                      /* 0x04 */
    VEC3 position;                  /* 0x08 */
    VEC3 velocity;                  /* 0x14 */
    const EnemyBoltConfig *config;  /* 0x20 */
} EnemyBolt;

typedef struct PAR_Group {
    struct PAR_Group *previous;     /* 0x00 */
    struct PAR_Group *next;         /* 0x04 */
    EnemyBolt *data;                /* 0x08 */
    unsigned short first;           /* 0x0C */
    unsigned short count;           /* 0x0E */
} PAR_Group;

typedef struct GCSSOUND_Handle {
    char pad_00[8];
    unsigned int sound;             /* 0x08 */
} GCSSOUND_Handle;

typedef struct GcsState {
    char pad_00000[0x44050];
    VEC3 shipPosition;              /* 0x44050 */
    float shipRadius;               /* 0x4405C */
} GcsState;

extern GcsState g_gcs;
extern const VEC3 g_zeroVec3;
extern VEC3 D_L24_003A2EC8;
extern GCSSOUND_Handle D_L24_003A5AA0;

extern float sqrtf(float x);
extern int IntersectRayWithSphere__FPfPC4VEC3T1fT1f(float *time, const VEC3 *start, const VEC3 *motion, float maxTime,
                                                    const VEC3 *center, float radiusSquared);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SplashBuiltinIDPC4VEC3N21(int id, const VEC3 *position,
                                                                             const VEC3 *velocity, const VEC3 *normal);
extern void GCSHIP_Damage__FPC4VEC3T0PC11GCS_HitInfo(const VEC3 *position, const VEC3 *motion, const GCS_HitInfo *info);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int source, const VEC3 *pos,
                                                                          GCSSOUND_Handle *sound, unsigned char loop,
                                                                          unsigned char force);
extern int GCSSOUND_IsPlaying__FP15GCSSOUND_Handle(GCSSOUND_Handle *sound);
extern void GCSSOUND_Stop__FP15GCSSOUND_Handle(GCSSOUND_Handle *sound);
extern void GCSSOUND_Move__FP15GCSSOUND_HandlePC4VEC3(GCSSOUND_Handle *sound, const VEC3 *pos);
extern void GCSSOUND_ScaleVolume__FP15GCSSOUND_Handlef(GCSSOUND_Handle *sound, float scale);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

/* Limits a value to the range from zero to half of twiceMax, and halves it. */
static __inline__ float HalfClamp(float value, float twiceMax)
{
    float twice = value + __builtin_fabsf(value);

    return (twice + twiceMax - __builtin_fabsf(twiceMax - twice)) * 0.25f;
}

void GCSPAR_EnemyBoltUpdateOnly__FP9PAR_Group(PAR_Group *group)
{
    float loudness = 0.0f;
    float shipX = g_gcs.shipPosition.x;
    float shipY = g_gcs.shipPosition.y;
    float shipZ = g_gcs.shipPosition.z;
    float radiusSquared = g_gcs.shipRadius * g_gcs.shipRadius;
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        EnemyBolt *bolt = block->data + block->first;
        EnemyBolt *end = bolt + block->count;

        do {
            const EnemyBoltConfig *config = bolt->config;
            float life = bolt->life - config->decay;

            if (life <= 0.0f) {
                *bolt = *--end;
                continue;
            }
            if (bolt->hit == 0.0f) {
                float stepX = bolt->velocity.x * life;
                float stepY = bolt->velocity.y * life;
                float stepZ = bolt->velocity.z * life;
                float dx = shipX - (bolt->position.x + stepX);
                float dy = shipY - (bolt->position.y + stepY);
                float dz = shipZ - (bolt->position.z + stepZ);
                float distance = dx * dx + dy * dy + dz * dz;

                if (distance < radiusSquared) {
                    VEC3 start;
                    VEC3 motion;
                    VEC3 hitPosition;
                    VEC3 hitNormal;
                    float hitTime;
                    float hit;

                    Add(&start, &bolt->position, &bolt->velocity);
                    Scale(&motion, &bolt->velocity, -config->length);
                    IntersectRayWithSphere__FPfPC4VEC3T1fT1f(&hitTime, &start, &motion, config->reach,
                                                             &D_L24_003A2EC8, radiusSquared);
                    AddScaled(&hitPosition, &start, &motion, hitTime);
                    hit = 1.0f - hitTime * config->length;
                    Set(&hitNormal, -motion.x, -motion.y, -motion.z);
                    GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SplashBuiltinIDPC4VEC3N21(2, &hitPosition, &g_zeroVec3,
                                                                                     &hitNormal);
                    GCSHIP_Damage__FPC4VEC3T0PC11GCS_HitInfo(&hitPosition, &motion, &bolt->config->hitInfo);
                    bolt->hit = hit;
                    GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(0x25, &hitPosition, 0, 0, 0);
                    continue;
                }
                if (distance < 400.0f)
                    loudness += HalfClamp(20.0f - sqrtf(distance), 26.0f);
            }
            bolt->life = life;
            bolt++;
        } while (bolt != end);
        block->count = end - (block->data + block->first);
    }

    loudness *= 1.0f / 65.0f;
    if (loudness > 0.02f) {
        float limit = 1.0f;

        loudness = *Min(&loudness, &limit);
        if (!GCSSOUND_IsPlaying__FP15GCSSOUND_Handle(&D_L24_003A5AA0))
            GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(0x28, &D_L24_003A2EC8, &D_L24_003A5AA0, 0, 0);
        else
            GCSSOUND_Move__FP15GCSSOUND_HandlePC4VEC3(&D_L24_003A5AA0, &D_L24_003A2EC8);
        GCSSOUND_ScaleVolume__FP15GCSSOUND_Handlef(&D_L24_003A5AA0, loudness);
    } else {
        GCSSOUND_Stop__FP15GCSSOUND_Handle(&D_L24_003A5AA0);
    }
}
