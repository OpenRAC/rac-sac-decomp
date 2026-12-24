/* QwarkBlaster_GetAimPos__FP4MobyP4VEC3 -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gets the point Qwark's blaster aims at. Returns 0 when the blaster has no
 * target.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct PLAYER {
    char pad_000[0x20];
    VEC3 forward;                           /* 0x020 */
    char pad_02C[0x238];
    unsigned int unk_264_0 : 20;            /* 0x264 */
    unsigned int unk_264_20 : 1;
    unsigned int unk_264_21 : 11;
} PLAYER;

typedef struct Reticle { char pad_00[0x28]; } Reticle;

typedef struct BlasterState {
    PLAYER *owner;                          /* 0x00 */
    int cooldown;                           /* 0x04 */
    Reticle reticle;                        /* 0x08 */
    struct Moby *target;                    /* 0x30 */
    unsigned char unk_34;                   /* 0x34 */
} BlasterState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char unk_47;                   /* 0x47 */
    char pad_48[0x10];
    BlasterState *state;                    /* 0x58 */
} Moby;

extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int a, int b);

int QwarkBlaster_GetAimPos__FP4MobyP4VEC3(Moby *self, VEC3 *out)
{
    BlasterState *state = self->state;

    if (state->target != 0) {
        MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(state->target, out, 1, 0);
        return 1;
    }
    return 0;
}
