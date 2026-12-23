/* HighStakesCard_FlipCard__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the card's current orientation and starts the flip that belongs to
 * the side it shows.
 */

typedef struct MATRIX3 MATRIX3;
typedef struct MATRIX4 MATRIX4;

typedef struct CardState {
    char pad_00[0x84];
    char startMatrix[0x24];     /* 0x84 */
    float flipTime;             /* 0xA8 */
} CardState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    CardState *state;           /* 0x58 */
    char pad_5C[0x14];
    int target;                 /* 0x70 */
} Moby;

extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *dst, const MATRIX4 *src);

void HighStakesCard_FlipCard__FP4Moby(Moby *moby)
{
    CardState *state = moby->state;

    VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4((MATRIX3 *)state->startMatrix, (const MATRIX4 *)moby);
    state->flipTime = 0.0f;
    if (moby->mode == 5) {
        moby->target = 0;
        moby->mode = 3;
    }
    if (moby->mode == 6) {
        moby->target = 0;
        moby->mode = 4;
    }
}
