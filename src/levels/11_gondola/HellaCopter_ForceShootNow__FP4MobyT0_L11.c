/* HellaCopter_ForceShootNow__FP4MobyT0 -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires a tracking rocket at the target from each launcher of the side whose
 * turn it is, then changes sides.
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

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float unk_3C;                   /* 0x3C */
    void *type;                     /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
} Moby;

typedef struct HellaCopterState {
    char pad_00[0x2C];
    unsigned char leftSide;         /* 0x2C */
} HellaCopterState;

extern const unsigned int D_L11_002C5610[];
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *pos, unsigned int bone, int a, int b);
extern int TrackingRocket_Launch__FP4VEC3T0P4Moby(VEC3 *pos, VEC3 *dir, Moby *target);

void HellaCopter_ForceShootNow__FP4MobyT0(Moby *self, Moby *target)
{
    HellaCopterState *state = self->state;
    unsigned char i;

    for (i = 0; i < 6; i++) {
        VEC3 pos;
        unsigned char launcher = state->leftSide ? i : i + 6;

        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &pos, D_L11_002C5610[launcher], 1, 0);
        TrackingRocket_Launch__FP4VEC3T0P4Moby(&pos, (VEC3 *)&self->forward, target);
    }
    state->leftSide ^= 1;
}
