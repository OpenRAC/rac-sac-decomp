/* Keycard_Init__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a keycard up with the colour of its kind; one the player already holds
 * asks to be removed.
 */

typedef struct KeycardParams {
    unsigned char id;               /* 0x00 */
} KeycardParams;

typedef struct KeycardState {
    float angle;                    /* 0x00 */
    float height;                   /* 0x04 */
} KeycardState;

typedef struct KeycardInfo {
    unsigned int color;             /* 0x00 */
    int name;                       /* 0x04 */
} KeycardInfo;

typedef struct Moby {
    char pad_00[0x34];
    float height;                   /* 0x34 */
    char pad_38[0x1C];
    KeycardParams *params;          /* 0x54 */
    KeycardState *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
} Moby;

extern const KeycardInfo D_L04_002CD4C8[];
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int index, unsigned char bit);

int Keycard_Init__FP4Moby(Moby *self)
{
    KeycardParams *params = self->params;
    KeycardState *state = self->state;
    const KeycardInfo *info = &D_L04_002CD4C8[params->id];

    state->height = self->height;
    state->angle = 0.0f;
    self->flags |= 0x40;
    self->color = info->color;
    if (GLOBAL_GetFlagBit__FUiUc(170, params->id))
        return -1;
    return 1;
}
