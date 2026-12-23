/* GCSPAR_PlayerBulletTrailUpdateOnly__FP9PAR_Group -- 696 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the player's bullets, removes the expired ones and those that hit
 * something, and emits the impact effect and sound.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct BulletTrailConfig {
    char pad_00[8];
    float field_08;             /* 0x08 */
    char pad_0C[0x14];
    float decay;                /* 0x20 */
    char pad_24[0xC];
    float range;                /* 0x30 */
    float motionScale;          /* 0x34 */
} BulletTrailConfig;

typedef struct BulletTrail {
    float life;                 /* 0x00 */
    VEC3 position;              /* 0x04 */
    VEC3 velocity;              /* 0x10 */
    const BulletTrailConfig *config; /* 0x1C */
} BulletTrail;

typedef struct PAR_Group {
    struct PAR_Group *previous; /* 0x00 */
    struct PAR_Group *next;     /* 0x04 */
    BulletTrail *data;          /* 0x08 */
    unsigned short first;       /* 0x0C */
    unsigned short count;       /* 0x0E */
} PAR_Group;

typedef struct HitTarget HitTarget;

typedef struct HitTargetClass {
    int field_00;               /* 0x00 */
    void (*getVelocity)(VEC3 *out, HitTarget *target); /* 0x04 */
} HitTargetClass;

struct HitTarget {
    const HitTargetClass *type; /* 0x00 */
};

struct GCS_HitInfo;
struct GCSWORLD_FindResult;

struct GcsWorld {
    char pad_000[0x17C];
    const struct GCSWORLD_FindResult *found; /* 0x17C */
};

extern struct GcsWorld g_gcs_world;
extern const char D_L24_0025C7A0[];

extern int GCSWORLD_FindInCapsule__FPC4VEC3T0ffii(const VEC3 *start, const VEC3 *motion, float length, float radius,
                                                  int a, int b);
extern HitTarget *GCSWORLD_CollideBulletSweptSphere__FPfP4VEC3T1PC4VEC3T3ffPC11GCS_HitInfoPC19GCSWORLD_FindResulti(
    float *time, VEC3 *position, VEC3 *normal, const VEC3 *start, const VEC3 *motion, float length, float radius,
    const void *info, const struct GCSWORLD_FindResult *found, int count);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SplashBuiltinIDPC4VEC3N21(int id, const VEC3 *position,
                                                                             const VEC3 *velocity, const VEC3 *normal);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int source, const VEC3 *pos, void *sound,
                                                                          unsigned char loop, unsigned char force);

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

static __inline__ HitTarget *CollideBullet(float *time, VEC3 *position, VEC3 *normal, const VEC3 *start,
                                           const VEC3 *motion, float radius, float length, const void *info)
{
    int count = GCSWORLD_FindInCapsule__FPC4VEC3T0ffii(start, motion, length, radius, 0, 0);

    if (count != 0)
        return GCSWORLD_CollideBulletSweptSphere__FPfP4VEC3T1PC4VEC3T3ffPC11GCS_HitInfoPC19GCSWORLD_FindResulti(
            time, position, normal, start, motion, length, radius, info, g_gcs_world.found, count);
    return 0;
}

void GCSPAR_PlayerBulletTrailUpdateOnly__FP9PAR_Group(PAR_Group *group)
{
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        BulletTrail *bullet = block->data + block->first;
        BulletTrail *end = bullet + block->count;

        do {
            float life = bullet->life;

            if (life <= 0.0f) {
                *bullet = *--end;
            } else {
                const BulletTrailConfig *config = bullet->config;
                VEC3 start;
                VEC3 motion;
                VEC3 hitPosition;
                VEC3 hitNormal;
                VEC3 hitVelocity;
                float hitTime;
                HitTarget *target;

                bullet->life = life - config->decay;
                AddScaled(&start, &bullet->position, &bullet->velocity, life);
                Scale(&motion, &bullet->velocity, config->motionScale);
                target = CollideBullet(&hitTime, &hitPosition, &hitNormal, &start, &motion, config->field_08,
                                       config->range, D_L24_0025C7A0);
                if (target != 0) {
                    target->type->getVelocity(&hitVelocity, target);
                    GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SplashBuiltinIDPC4VEC3N21(0, &hitPosition, &hitVelocity,
                                                                                     &hitNormal);
                    GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(11, &hitPosition, 0, 0, 0);
                    *bullet = *--end;
                } else {
                    bullet++;
                }
            }
        } while (bullet != end);
        block->count = end - (block->data + block->first);
    }
}
