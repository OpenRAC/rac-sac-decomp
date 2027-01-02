/* ClankShip_Init__FP4Moby -- 336 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up Clank's ship: resolves its links, resets its motion and starts the
 * engine sound. Fails when the ship has no path to fly.
 * The retail code also stores phase 4 before the 0 that replaces it, and the base
 * drawing flags before the value that adds the mode's own flag.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct SoundHandle { unsigned int data[2]; } SoundHandle;
struct Moby;

typedef struct MobyLink { struct Moby *moby; } MobyLink;
typedef struct CurveLink { void *curve; } CurveLink;

typedef struct ShipParams {
    MobyLink target;                        /* 0x00 */
    CurveLink exitPath;                     /* 0x04 */
    CurveLink path;                         /* 0x08 */
} ShipParams;

typedef struct ShipState {
    VEC3 velocity;                          /* 0x00 */
    char pad_0C[4];
    VEC3 unk_10;                            /* 0x10 */
    char pad_1C[4];
    unsigned char unk_20;                   /* 0x20 */
    unsigned char unk_21;                   /* 0x21 */
    char pad_22[2];
    float unk_24;                           /* 0x24 */
    float unk_28;                           /* 0x28 */
    float unk_2C;                           /* 0x2C */
    int sound;                              /* 0x30 */
} ShipState;

typedef struct AnimSet {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *moby);    /* 0xB0 */
} AnimSet;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47;
    AnimSet *animSet;                       /* 0x48 */
    char pad_4C[8];
    ShipParams *params;                     /* 0x54 */
    ShipState *state;                       /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
} Moby;

extern VEC3 g_zeroVec3;
extern SoundHandle D_L04_003CD558;
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern void ClankShip_PostAnimCB__FP4Moby(Moby *moby);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *handle, float volume, float pitch, int loop, float distance, unsigned char channel, int unique);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int ClankShip_Init__FP4Moby(Moby *moby)
{
    ShipParams *params = moby->params;
    ShipState *state = moby->state;

    moby->phase = 4;
    if (MOBY_InitMobyLink__FP8MobyLinkb(&params->target, 0)) {
        moby->phase = 0;
    }
    MOBY_InitCurveLink__FP9CurveLink(&params->exitPath);
    if (!MOBY_InitCurveLink__FP9CurveLink(&params->path)) {
        return 0;
    }
    moby->updateDistance = 0x78;
    moby->drawDistance = 0x78;
    moby->flags |= 0x1000000;
    moby->drawFlags = 0x41;
    if (moby->mode == 1) {
        moby->drawFlags |= 0x80;
    } else {
        moby->drawFlags |= 0x20;
    }
    CopyVec3(&state->velocity, &g_zeroVec3);
    CopyVec3(&state->unk_10, &g_zeroVec3);
    state->unk_20 = 0;
    state->unk_21 = 0;
    moby->animSet->postAnim = ClankShip_PostAnimCB__FP4Moby;
    state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L04_003CD558, 1.0f, 1.0f, 1, 1.0f, 0, 0);
    state->unk_24 = state->unk_28 = 0.0f;
    state->unk_2C = 5.0f * (1.0f / 25.0f);
    return 1;
}
