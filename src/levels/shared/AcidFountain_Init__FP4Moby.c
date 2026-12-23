/* AcidFountain_Init__FP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the fountain's state and looks up the settings of its form.
 */

typedef struct AcidFountainFormInfo {
    unsigned int formId;            /* 0x00 */
    unsigned int textureAsset;      /* 0x04 */
    int texture;                    /* 0x08 */
    char pad_0C[0x4];
    int unk_10;                     /* 0x10 */
    char pad_14[0x30];
} AcidFountainFormInfo;

typedef struct AcidFountainState {
    float unk_00;                   /* 0x00 */
    int unk_04;                     /* 0x04 */
    int unk_08[8];                  /* 0x08 */
    AcidFountainFormInfo *info;     /* 0x28 */
} AcidFountainState;

typedef struct Moby {
    char pad_00[0x58];
    AcidFountainState *state;       /* 0x58 */
    char pad_5C[0x8];
    int flags;                      /* 0x64 */
    int unk_68;                     /* 0x68 */
    char pad_6C[0x4];
    int unk_70;                     /* 0x70 */
} Moby;

extern AcidFountainFormInfo *AcidFountain_GetFormInfo__FP4Moby(Moby *moby);

int AcidFountain_Init__FP4Moby(Moby *moby)
{
    AcidFountainState *state = moby->state;
    unsigned int i;

    moby->flags &= ~0x20;
    moby->unk_70 = 0;
    state->unk_00 = 0.5f;
    state->info = AcidFountain_GetFormInfo__FP4Moby(moby);
    for (i = 0; i < 8; i++)
        state->unk_08[i] = 0;
    state->unk_04 = 0;
    moby->unk_68 = state->info->unk_10;
    return 1;
}
