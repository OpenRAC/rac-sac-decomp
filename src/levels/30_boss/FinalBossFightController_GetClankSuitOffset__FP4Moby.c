/* FinalBossFightController_GetClankSuitOffset__FP4Moby -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the offset at which Clank sits in the current suit, or nothing for an
 * unknown suit.
 */

typedef struct SuitStatus {
    int timer; /* 0x00 */
    int state; /* 0x04 */
} SuitStatus;

typedef struct BossState {
    int activatedCount; /* 0x00 */
    int currentSuit; /* 0x04 */
    SuitStatus suits[3]; /* 0x08 */
    char pad_20[0x40];
    unsigned char klunkDefeated; /* 0x60 */
    unsigned char suitDefeated; /* 0x61 */
    unsigned char movieFinished; /* 0x62 */
    unsigned char moviePending; /* 0x63 */
} BossState;

typedef struct Moby {
    char pad_00[0x58];
    BossState *state; /* 0x58 */
} Moby;


typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

extern const VEC4 D_L30_00298558[3];

const VEC4 *FinalBossFightController_GetClankSuitOffset__FP4Moby(Moby *self)
{
    switch (self->state->currentSuit) {
    case 0:
        return &D_L30_00298558[0];
    case 2:
        return &D_L30_00298558[1];
    case 1:
        return &D_L30_00298558[2];
    default:
        return 0;
    }
}
