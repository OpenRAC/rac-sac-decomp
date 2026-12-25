/* OmniKeyController_GetTopMostTile__FP4Mobyi -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the last tile of a stack, or null when the stack is empty.
 */

typedef struct OmniKeyParams {
    int nStacks;                /* 0x00 */
    int nProngs;                /* 0x04 */
} OmniKeyParams;

typedef struct OmniKeyTile {
    int kind;                   /* 0x00 */
    float x;                    /* 0x04 */
    float y;                    /* 0x08 */
    char pad_0C[4];
    int timer;                  /* 0x10 */
    char pad_14[4];
} OmniKeyTile;

typedef struct OmniKeyProng {
    OmniKeyTile tile;           /* 0x00 */
    OmniKeyTile extraTile;      /* 0x18 */
    int phase;                  /* 0x30 */
    int unk_34;                 /* 0x34 */
    int column;                 /* 0x38 */
    int unk_3C;                 /* 0x3C */
    float unk_40;               /* 0x40 */
    int height;                 /* 0x44 */
    unsigned char hasExtraTile; /* 0x48 */
    char pad_49[3];
} OmniKeyProng;

typedef struct OmniKeyStack {
    int height;                 /* 0x00 */
    int count;                  /* 0x04 */
    OmniKeyTile tiles[9];       /* 0x08 */
    int pairMatches;            /* 0xE0 */
} OmniKeyStack;

typedef struct OmniKeyData {
    char pad_000[8];
    OmniKeyProng prongs[9];     /* 0x008 */
    char pad_2B4[4];
    OmniKeyStack stacks[9];     /* 0x2B8 */
} OmniKeyData;

typedef struct Moby {
    char pad_00[0x54];
    OmniKeyParams *params;      /* 0x54 */
    OmniKeyData *data;          /* 0x58 */
} Moby;

OmniKeyTile *OmniKeyController_GetTopMostTile__FP4Mobyi(Moby *self, int column)
{
    OmniKeyStack *stack = &self->data->stacks[column];

    if (stack->count != 0)
        return &stack->tiles[stack->count - 1];
    return 0;
}
