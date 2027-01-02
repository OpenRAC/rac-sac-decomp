/* VehicleMissile_Fire__FP4VEC3T0P4MobyT2 -- 600 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Launches a missile from a position along a direction, at a target and for an owner,
 * rolled around its direction by a random amount.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct MissileState {
    Moby *target;                   /* 0x00 */
    Moby *owner;                    /* 0x04 */
    float turnSpeed;                /* 0x08 */
    float dustCount;                /* 0x0C */
    float smokeCount;               /* 0x10 */
    unsigned int sound;             /* 0x14 */
} MissileState;

typedef struct SoundHandle {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SoundHandle;

extern SoundHandle g_l09rSoundHandle[];
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
    const MATRIX4 *matrix, int form);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(VEC3 *right, VEC3 *up, const VEC3 *forward,
    const VEC3 *upHint);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *matrix, float x,
    float y, float z);
extern void VehicleSection_RegisterDynamicMoby__FP4Moby(Moby *moby);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby,
    const SoundHandle *sound, float volume, float pitch, int is3D, float distance,
    unsigned char priority, int looped);

static __inline__ void ScaleMatrix(MATRIX4 *matrix, float scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, matrix, scale, scale, scale);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ const SoundHandle *Sound(int i)
{
    return &g_l09rSoundHandle[i];
}

/* Picks a random point on the unit sphere. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float c;
    float s;
    float radius;

    out->z = (float)rand() * 9.31322575e-10f - 1.0f;
    angle = (float)rand() * 2.92583624e-09f - 3.14159274f;
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    radius = sqrtf(1.0f - out->z * out->z);
    out->x = c * radius;
    out->y = s * radius;
}

void VehicleMissile_Fire__FP4VEC3T0P4MobyT2(VEC3 *position, VEC3 *direction, Moby *target,
                                            Moby *owner)
{
    Moby *missile = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x975DE41A, 0x6DBC81BB, 0, 0);

    if (missile != 0) {
        MissileState *state = missile->state;
        VEC3 upHint;

        state->target = target;
        state->owner = owner;
        state->turnSpeed = 0.0f;
        state->dustCount = 0.0f;
        state->smokeCount = 0.0f;
        RandomDirection(&upHint);
        VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2((VEC3 *)&missile->matrix.right,
            (VEC3 *)&missile->matrix.up, direction, &upHint);
        Copy((VEC3 *)&missile->matrix.forward, direction);
        Copy((VEC3 *)&missile->matrix.pos, position);
        ScaleMatrix(&missile->matrix, 0.75f);
        VehicleSection_RegisterDynamicMoby__FP4Moby(missile);
        missile->timer = 100.0f;
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(missile, Sound(22),
            1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
}
