/* GCSHIP_FireRocket__FPC4VEC3 -- 584 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires a rocket from the given position. It leaves in a random direction around the
 * ship's heading and aims at a random enemy in front of the ship, or at its own starting
 * point when there is none. Every third rocket plays the launch sound.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX43 { VEC3 right, up, forward, pos; } MATRIX43;
typedef struct MATRIX3 { VEC3 right, up, forward; } MATRIX3;
typedef struct GCSSOUND_Handle { int id[4]; } GCSSOUND_Handle;
typedef struct GCS_PlayerMissileActorTroupe { char pad_00[0x3C]; } GCS_PlayerMissileActorTroupe;

typedef struct GCSHIP {
    char pad_000[0x9C];
    MATRIX43 matrix;                        /* 0x09C */
    char pad_0CC[0xD4];
    GCS_PlayerMissileActorTroupe missiles[1]; /* 0x1A0 */
    char pad_1DC[0x14];
    int rocketSoundDelay;                   /* 0x1F0 */
} GCSHIP;

typedef struct GCSHIP_Rocket {
    int model;                              /* 0x00 */
    unsigned int flash;                     /* 0x04 */
    char pad_08[0x18];
    float searchRadius;                     /* 0x20 */
    char pad_24[0x40];
} GCSHIP_Rocket;

typedef struct GCSWORLD {
    char pad_000[0x78];
    MATRIX43 matrix;                        /* 0x078 */
    char pad_0A8[0xD4];
    const VEC3 **found;                     /* 0x17C */
} GCSWORLD;

extern GCSHIP g_gcship;
extern GCSWORLD g_gcs_world;
extern const GCSHIP_Rocket D_L24_0025C960[1];
extern int rand(void);
extern void MU_RandSeedDirectionVec3__FP4VEC3ffff(VEC3 *out, float a, float b, float c, float d);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern int GCSWORLD_FindInCapsule__FPC4VEC3T0ffii(const VEC3 *start, const VEC3 *direction, float length, float radius, int a, int b);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void GCS_PlayerMissileEmit__FP28GCS_PlayerMissileActorTroupePC4VEC3N21(GCS_PlayerMissileActorTroupe *troupe, const VEC3 *pos, const VEC3 *direction, const VEC3 *target);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int source, const VEC3 *pos, GCSSOUND_Handle *sound, unsigned char loop, unsigned char force);

static __inline__ float Along(const VEC3 *v, float x, float y, float z)
{
    return v->x * x + v->y * y + v->z * z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void GCSHIP_FireRocket__FPC4VEC3(const VEC3 *pos)
{
    VEC3 seed;
    VEC3 direction;
    VEC3 target;
    const VEC3 **found;
    int count;
    int delay;

    MU_RandSeedDirectionVec3__FP4VEC3ffff(&seed, 0.97f, 1.0f, (float)rand(), (float)rand());
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&direction, (const MATRIX3 *)&g_gcship.matrix, &seed);
    count = GCSWORLD_FindInCapsule__FPC4VEC3T0ffii(&g_gcship.matrix.pos, &g_gcship.matrix.forward, 300.0f, D_L24_0025C960[0].searchRadius, 12, 12);
    found = g_gcs_world.found;
    if (count > 0) {
        const MATRIX43 *view = &g_gcs_world.matrix;
        float x = view->forward.x;
        float y = view->forward.y;
        float z = view->forward.z;
        float depth = Along(pos, x, y, z);
        const VEC3 **it = found;
        const VEC3 **end = found + count;

        do {
            if (Along(*it, x, y, z) < depth) {
                *it = *--end;
            } else {
                it++;
            }
        } while (it != end);
        count = end - found;
    }
    if (count > 0) {
        Copy(&target, found[(unsigned int)(rand() >> 17) % count]);
    } else {
        Set(&target, pos->x, pos->y, pos->z);
    }
    GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(D_L24_0025C960[0].flash, pos);
    GCS_PlayerMissileEmit__FP28GCS_PlayerMissileActorTroupePC4VEC3N21(&g_gcship.missiles[0], pos, &direction, &target);
    delay = g_gcship.rocketSoundDelay - 1;
    if (delay < 0) {
        GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(4, pos, 0, 0, 0);
        delay = 2;
    }
    g_gcship.rocketSoundDelay = delay;
}
