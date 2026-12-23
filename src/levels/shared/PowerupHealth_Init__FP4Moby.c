/* PowerupHealth_Init__FP4Moby -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the parameters and state of a health powerup.
 */

typedef struct PowerupParams {
    int slots[8];                   /* 0x00 */
    int unk_20;                     /* 0x20 */
    int unk_24;                     /* 0x24 */
    int unk_28;                     /* 0x28 */
    int unk_2C;                     /* 0x2C */
    char pad_30[0x14];
    int unk_44;                     /* 0x44 */
} PowerupParams;

typedef struct PowerupState {
    int unk_00;                     /* 0x00 */
    char pad_04[0x24];
    int unk_28;                     /* 0x28 */
} PowerupState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    PowerupParams *params;          /* 0x54 */
    PowerupState *state;            /* 0x58 */
} Moby;

int PowerupHealth_Init__FP4Moby(Moby *moby)
{
    PowerupParams *params = moby->params;
    PowerupState *state = moby->state;
    unsigned int i;

    for (i = 0; i < 8; i++) {
        params->slots[i] = 0;
    }
    params->unk_28 = 0;
    params->unk_2C = 0;
    params->unk_20 = 0;
    params->unk_24 = 0;
    params->unk_44 = 0;
    moby->mode = 6;
    state->unk_00 = 0;
    state->unk_28 = 0;
    return 1;
}
