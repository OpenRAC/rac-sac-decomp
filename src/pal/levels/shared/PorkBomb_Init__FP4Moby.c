/* PorkBomb_Init__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets the starting values of a pork bomb.
 */

typedef struct PorkBombState {
    char pad_00[0x40];
    float scale;                /* 0x40 */
    float unk_44;               /* 0x44 */
    int unk_48;                 /* 0x48 */
    int unk_4C;                 /* 0x4C */
    int level;                  /* 0x50 */
    char pad_54[0xD4 - 0x54];
    int unk_D4;                 /* 0xD4 */
} PorkBombState;

typedef struct Moby {
    char pad_00[0x58];
    PorkBombState *state;       /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x78 - 0x68];
    unsigned int unk_78 : 16;   /* 0x78 */
    unsigned int unk_7A : 4;
    unsigned int unk_7A_4 : 12;
} Moby;

int PorkBomb_Init__FP4Moby(Moby *self)
{
    PorkBombState *state = self->state;

    self->unk_7A = 2;
    self->flags |= 0x1000;
    state->scale = 1.0f;
    state->unk_44 = 250.0f;
    state->unk_48 = 0;
    state->unk_4C = 0;
    state->level = 0;
    state->unk_D4 = 0;
    return 1;
}
