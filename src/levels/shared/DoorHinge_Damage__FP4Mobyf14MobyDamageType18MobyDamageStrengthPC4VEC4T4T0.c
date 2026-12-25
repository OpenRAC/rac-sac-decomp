/* DoorHinge_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 576 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hits a hinged door: only one kind of attacker can damage it. The door plays its sound
 * unless it is still playing, is marked open, throws sparks near the hit point and is
 * destroyed when it has no health left.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct DoorHingeParams {
    unsigned char staysBroken;      /* 0x00 */
} DoorHingeParams;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0x10];
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct DoorHingeState {
    WorldGridTransientLink link;    /* 0x00 */
    float health;                   /* 0x18 */
    unsigned char open;             /* 0x1C */
    char pad_1D[3];
    unsigned int sound;             /* 0x20 */
} DoorHingeState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    DoorHingeParams *params;        /* 0x54 */
    DoorHingeState *state;          /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
} Moby;

typedef struct SPARK_Config SPARK_Config;

typedef struct SPARK_ConeEmitter {
    VEC3 axisX;                     /* 0x00 */
    VEC3 axisY;                     /* 0x0C */
    VEC3 axisZ;                     /* 0x18 */
    VEC3 center;                    /* 0x24 */
    float radius0;                  /* 0x30 */
    float radius1;                  /* 0x34 */
    float angle;                    /* 0x38 */
    float floorHeight;              /* 0x3C */
    const SPARK_Config *config;     /* 0x40 */
} SPARK_ConeEmitter;

extern SOUND_ASSET_HANDLE D_L16_003B9670[2];
extern const SPARK_Config D_L16_002B8A48;
extern int D_L16_002762B4;
extern const VEC3 G_UpVector;

extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int positional, float range, unsigned char priority, int loop);
extern void GU_GetDamageDir__FP4VEC3PC7MATRIX4PC4VEC4T2P4Moby(VEC3 *out, const MATRIX4 *matrix, const VEC4 *hitPos, const VEC4 *hitDir, Moby *source);
extern int rand(void);
extern void EmitParticles__FiPC17SPARK_ConeEmitteriff(int system, const SPARK_ConeEmitter *emitter, int count, float age, float step);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ int RandomInt(int low, int high)
{
    int range = high - low;

    return low + rand() % range;
}

/* Takes health from the door and tells whether it is broken. */
static __inline__ int TakeDamage(DoorHingeState *state, float damage)
{
    state->health -= damage;
    return state->health <= 0.0f;
}

int DoorHinge_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *hitPos, const VEC4 *hitDir, Moby *source)
{
    DoorHingeState *state = self->state;
    SPARK_ConeEmitter emitter;
    int count;

    if (source == 0 || source->type->id != 0xDDE92617 || self->mode != 1)
        return 0;
    if (!SOUND_IsHandleValid__FUi(state->sound))
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L16_003B9670[0], 1.0f, 1.0f, 1, 1.0f, 0, 0);
    state->open = 1;
    self->flags &= ~0x10;
    GU_GetDamageDir__FP4VEC3PC7MATRIX4PC4VEC4T2P4Moby(&emitter.axisZ, &self->matrix, hitPos, hitDir, source);
    CopyVec3(&emitter.axisY, &G_UpVector);
    emitter.axisX.x = emitter.axisZ.z;
    emitter.axisX.y = 0.0f;
    emitter.axisX.z = -emitter.axisZ.x;
    emitter.center.x = hitPos->x + emitter.axisZ.x * 0.5f;
    emitter.center.y = hitPos->y + emitter.axisZ.y * 0.5f;
    emitter.center.z = hitPos->z + emitter.axisZ.z * 0.5f;
    emitter.center.y += 0.25f;
    emitter.config = &D_L16_002B8A48;
    emitter.radius0 = 0.1f;
    emitter.radius1 = 0.25f;
    emitter.floorHeight = self->matrix.row[3].y;
    emitter.angle = 3.14159265f / 6.0f;
    count = RandomInt(50, 100);
    EmitParticles__FiPC17SPARK_ConeEmitteriff(D_L16_002762B4, &emitter, count, 0.0f, 0.0f);
    if (TakeDamage(state, damage)) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return 3;
    }
    return 2;
}
