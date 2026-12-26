/* GCSPAR_EnemyBulletUpdateOnly__FP9PAR_Group -- 1152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the enemy bullets, removes the expired ones and those that hit the
 * ship, and sets the volume of the fly-by sound from the bullets near the ship.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GCS_HitInfo {
    int unk_00;                 /* 0x00 */
} GCS_HitInfo;

typedef struct EnemyBulletConfig {
    char pad_00[0x10];
    GCS_HitInfo hitInfo;        /* 0x10 */
} EnemyBulletConfig;

typedef struct EnemyBullet {
    float life;                 /* 0x00 */
    float decay;                /* 0x04 */
    VEC3 position;              /* 0x08 */
    VEC3 velocity;              /* 0x14 */
    int field_20;               /* 0x20 */
    const EnemyBulletConfig *config; /* 0x24 */
} EnemyBullet;

typedef struct PAR_Group {
    struct PAR_Group *previous; /* 0x00 */
    struct PAR_Group *next;     /* 0x04 */
    EnemyBullet *data;          /* 0x08 */
    unsigned short first;       /* 0x0C */
    unsigned short count;       /* 0x0E */
} PAR_Group;

typedef struct GCSSOUND_Handle {
    char pad_00[8];
    unsigned int sound;         /* 0x08 */
} GCSSOUND_Handle;

struct GcsState {
    char pad_00000[0x44050];
    VEC3 shipPosition;          /* 0x44050 */
    float shipRadius;           /* 0x4405C */
};

extern struct GcsState g_gcs;
extern GCSSOUND_Handle g_gcspar;
extern const VEC3 D_L24_003A2EC8;
extern const VEC3 g_zeroVec3;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SplashBuiltinIDPC4VEC3N21(int id, const VEC3 *position,
                                                                             const VEC3 *velocity, const VEC3 *normal);
extern void GCSHIP_Damage__FPC4VEC3T0PC11GCS_HitInfo(const VEC3 *position, const VEC3 *direction, const GCS_HitInfo *info);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int source, const VEC3 *pos,
                                                                          GCSSOUND_Handle *sound, unsigned char loop,
                                                                          unsigned char force);
extern int GCSSOUND_IsPlaying__FP15GCSSOUND_Handle(GCSSOUND_Handle *sound);
extern void GCSSOUND_Move__FP15GCSSOUND_HandlePC4VEC3(GCSSOUND_Handle *sound, const VEC3 *pos);
extern void GCSSOUND_ScaleVolume__FP15GCSSOUND_Handlef(GCSSOUND_Handle *sound, float volume);
extern void GCSSOUND_Stop__FP15GCSSOUND_Handle(GCSSOUND_Handle *sound);

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ float LengthSquared(float x, float y, float z)
{
    return x * x + y * y + z * z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(LengthSquared(v->x, v->y, v->z));
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *in)
{
    float scale = 1.0f / Length(in);

    Scale(out, in, scale);
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

/* Loudness of one bullet: falls off with the distance, limited near the ship. */
static __inline__ float Loudness(float distance)
{
    float near = 20.0f - distance;

    near = near + fabsf(near);
    return (near + 28.0f - fabsf(28.0f - near)) * 0.25f;
}

void GCSPAR_EnemyBulletUpdateOnly__FP9PAR_Group(PAR_Group *group)
{
    float shipX = g_gcs.shipPosition.x;
    float shipY = g_gcs.shipPosition.y;
    float shipZ = g_gcs.shipPosition.z;
    float radiusSquared = g_gcs.shipRadius * g_gcs.shipRadius;
    float volume = 0.0f;
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        EnemyBullet *bullet = block->data + block->first;
        EnemyBullet *end = bullet + block->count;

        do {
            float life = bullet->life - bullet->decay;

            if (life <= 0.0f) {
                *bullet = *--end;
            } else {
                float x = bullet->position.x + bullet->velocity.x;
                float y = bullet->position.y + bullet->velocity.y;
                float z = bullet->position.z + bullet->velocity.z;
                float distanceSquared;

                bullet->position.x = x;
                bullet->position.y = y;
                bullet->position.z = z;
                distanceSquared = LengthSquared(shipX - x, shipY - y, shipZ - z);
                if (distanceSquared < radiusSquared) {
                    VEC3 position;
                    VEC3 direction;
                    VEC3 normal;

                    position.x = x;
                    position.y = y;
                    position.z = z;
                    Normalize(&direction, &bullet->velocity);
                    Negate(&normal, &direction);
                    GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SplashBuiltinIDPC4VEC3N21(1, &position, &g_zeroVec3, &normal);
                    GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(36, &position, 0, 0, 0);
                    GCSHIP_Damage__FPC4VEC3T0PC11GCS_HitInfo(&position, &direction, &bullet->config->hitInfo);
                    *bullet = *--end;
                } else {
                    if (distanceSquared < 400.0f)
                        volume += Loudness(sqrtf(distanceSquared));
                    bullet->life = life;
                    bullet++;
                }
            }
        } while (bullet != end);
        block->count = end - (block->data + block->first);
    }
    volume *= 1.0f / 70.0f;
    if (volume > 0.02f) {
        float one = 1.0f;

        volume = *Min(&volume, &one);
        if (!GCSSOUND_IsPlaying__FP15GCSSOUND_Handle(&g_gcspar))
            GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(39, &D_L24_003A2EC8, &g_gcspar, 0, 0);
        else
            GCSSOUND_Move__FP15GCSSOUND_HandlePC4VEC3(&g_gcspar, &D_L24_003A2EC8);
        GCSSOUND_ScaleVolume__FP15GCSSOUND_Handlef(&g_gcspar, volume);
    } else {
        GCSSOUND_Stop__FP15GCSSOUND_Handle(&g_gcspar);
    }
}
