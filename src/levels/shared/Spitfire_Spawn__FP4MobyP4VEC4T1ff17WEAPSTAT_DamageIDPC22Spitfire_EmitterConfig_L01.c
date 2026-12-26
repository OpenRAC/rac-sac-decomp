/* Spitfire_Spawn__FP4MobyP4VEC4T1ff17WEAPSTAT_DamageIDPC22Spitfire_EmitterConfig -- 516 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates one whip of the spitfire at a position, turned upright into its flying direction, and
 * starts its loop and launch sounds. Nothing is created when the life time is below thirty.
 * Returns the new object, or null.
 *
 * Without effect: SetFourthColumn() writes 1.0 to the fourth component of the position, which the
 * copy of the position behind it overwrites at once, so the compiler removes that store. It only
 * shows in the constant 1.0, which is loaded in front of the test of the new object although the
 * first use left is behind it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int bank;              /* 0x00 */
    unsigned int sound;             /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct Spitfire_EmitterConfig {
    char pad_00[0x4C];
    SOUND_ASSET_HANDLE loopSound;   /* 0x4C */
    SOUND_ASSET_HANDLE launchSound; /* 0x54 */
} Spitfire_EmitterConfig;

typedef struct Moby Moby;

typedef struct SpitfireState {
    Moby *owner;                    /* 0x00 */
    VEC3 direction;                 /* 0x04 */
    float life;                     /* 0x10 */
    VEC3 up;                        /* 0x14 */
    float speed;                    /* 0x20 */
    int damageId;                   /* 0x24 */
    unsigned int sound;             /* 0x28 */
    const Spitfire_EmitterConfig *config; /* 0x2C */
} SpitfireState;

struct Moby {
    char pad_00[0x58];
    SpitfireState *state;           /* 0x58 */
    char pad_5C[0x14];
    float life;                     /* 0x70 */
};

extern const VEC3 G_UpVector;
extern const Spitfire_EmitterConfig g_fireWhipEmitDefault;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int flags);
extern Moby *MOBY_GetOwner__FPC4Moby(const Moby *self);
extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *self,
    const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop, float a, unsigned char b, int c);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

/* Fills the fourth column of a matrix whose rows are given as vectors of three components. */
static __inline__ void SetFourthColumn(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

Moby *Spitfire_Spawn__FP4MobyP4VEC4T1ff17WEAPSTAT_DamageIDPC22Spitfire_EmitterConfig(Moby *parent, const VEC4 *pos,
    const VEC4 *direction, float speed, float life, int damageId, const Spitfire_EmitterConfig *config)
{
    MATRIX4 m;
    Moby *moby;
    SpitfireState *state;

    if (life < 30.0f)
        return 0;
    Copy((VEC3 *)&m.forward, (const VEC3 *)direction);
    Copy((VEC3 *)&m.up, &G_UpVector);
    Cross((VEC3 *)&m.right, &G_UpVector, (const VEC3 *)direction);
    SetFourthColumn(&m);
    Copy4(&m.pos, pos);
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x3795CB33, 0, &m, 0);
    if (moby == 0)
        return 0;
    moby->life = life;
    state = moby->state;
    Copy(&state->direction, (const VEC3 *)direction);
    Copy(&state->up, (const VEC3 *)&m.up);
    state->life = life;
    state->speed = speed;
    state->owner = MOBY_GetOwner__FPC4Moby(parent);
    state->damageId = damageId;
    state->config = config != 0 ? config : &g_fireWhipEmitDefault;
    state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &state->config->loopSound, 1.0f, 1.0f,
        1, 1.0f, 0, 0);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &state->config->launchSound, 1.0f, 1.0f, 1, 1.0f, 0,
        0);
    return moby;
}
