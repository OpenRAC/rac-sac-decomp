/* HellaCopter_Init__FP4Moby -- 260 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Places the helicopter at the start of its path, facing along it, and starts its
 * engine sound.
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

typedef VEC4 QUAT;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct Curve {
    char pad_00[4];
    VEC4 *points;                   /* 0x04 */
    char pad_08[0xE];
    unsigned char type;             /* 0x16 */
} Curve;

typedef struct HellaCopterParams {
    Curve *path;                    /* 0x00 */
} HellaCopterParams;

typedef struct HellaCopterState {
    VEC3 pathPos;                   /* 0x00 */
    QUAT rotation;                  /* 0x0C */
    float speed;                    /* 0x1C */
    float acceleration;             /* 0x20 */
    float turnSpeed;                /* 0x24 */
    char pad_28[4];
    unsigned char unk_2C;           /* 0x2C */
    unsigned char pathIndex;        /* 0x2D */
    char pad_2E[2];
    int sound;                      /* 0x30 */
} HellaCopterState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    HellaCopterParams *params;      /* 0x54 */
    HellaCopterState *state;        /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern int MOBY_InitCurveLink__FP9CurveLink(Curve **link);
extern void HellaCopter_GetTargetPathQuaternion__FP4MobyP4QUATPC4VEC3(Moby *moby, QUAT *rotation,
    const VEC3 *target);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby,
    const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int positional, float distance,
    unsigned char channel, int unk);
extern SOUND_ASSET_HANDLE D_L11_003C6208;

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int HellaCopter_Init__FP4Moby(Moby *self)
{
    HellaCopterParams *params = self->params;

    if (MOBY_InitCurveLink__FP9CurveLink(&params->path)) {
        const Curve *path = params->path;
        HellaCopterState *state;

        if (path->type != 1)
            return 0;

        state = self->state;
        CopyVector(&state->pathPos, (VEC3 *)&path->points[0]);
        CopyVector(&self->pos, &state->pathPos);
        state->speed = 20.0f * (1.0f / 50.0f);
        state->unk_2C = 1;
        state->pathIndex = 0;
        state->acceleration = 0.0f;
        state->turnSpeed = 0.0f;
        HellaCopter_GetTargetPathQuaternion__FP4MobyP4QUATPC4VEC3(self, &state->rotation,
            (VEC3 *)&path->points[1]);
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self,
            &D_L11_003C6208, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        self->mode = 0;
        self->flags |= 0x20;
        return 1;
    }
    return 0;
}
