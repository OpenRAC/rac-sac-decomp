/* OmniKeyController_UpdateProngs_DropTile__FP4MobyP12OmniKeyProngP11OmniKeyTile -- 1492 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Drops the tile or pair of tiles of a prong: on top of the stack below it, or, when
 * the prong is beside the stacks, under the lowest stack that starts with another
 * tile. The puzzle fails when the stack is full.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct OmniKeyTile {
    unsigned int type;              /* 0x00 */
    float pos[2];                   /* 0x04 */
    unsigned char unk_0C;           /* 0x0C */
    unsigned char unk_0D;           /* 0x0D */
    char pad_0E[7];
    unsigned char unk_15;           /* 0x15 */
    char pad_16[2];
} OmniKeyTile;

typedef struct OmniKeyProng {
    OmniKeyTile tile;               /* 0x00 */
    OmniKeyTile extraTile;          /* 0x18 */
    int state;                      /* 0x30 */
    int timer;                      /* 0x34 */
    int column;                     /* 0x38 */
    char pad_3C[0xC];
    unsigned char hasExtraTile;     /* 0x48 */
    char pad_49[3];
} OmniKeyProng;

typedef struct OmniKeyStack {
    int height;                     /* 0x00 */
    int count;                      /* 0x04 */
    OmniKeyTile tiles[9];           /* 0x08 */
    int unk_E0;                     /* 0xE0 */
} OmniKeyStack;

typedef struct ControllerState {
    int cursor;                     /* 0x000 */
    char pad_004[0x2B4];
    OmniKeyStack stacks[9];         /* 0x2B8 */
    char pad_ABC[4];
    int score;                      /* 0xAC0 */
    char pad_AC4[0x2C];
    int unk_AF0;                    /* 0xAF0 */
    char pad_AF4[8];
    unsigned int lastType;          /* 0xAFC */
} ControllerState;

typedef struct ControllerParams {
    int stackCount;                 /* 0x00 */
    int prongCount;                 /* 0x04 */
} ControllerParams;

typedef struct Moby {
    char pad_00[0x54];
    ControllerParams *params;       /* 0x54 */
    ControllerState *state;         /* 0x58 */
} Moby;

extern SOUND_ASSET_HANDLE D_L04_003D14C0;

extern int rand(void);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *h, const VEC3 *pos,
    float volume, float pitch, int a, float b, float c, float d);
extern unsigned int OmniKeyTile_GetRandomTexture__FUi(unsigned int exclude);
extern void OmniKeyTile_ResetTile__FP11OmniKeyTilebN31(OmniKeyTile *tile, int a, int b, int c, int d);
extern void OmniKeyTile_CalculatePosition__FP4MobyP11OmniKeyTileii(Moby *self, OmniKeyTile *tile,
    int row, int column);
extern void OmniKeyController_PuzzleFailed__FP4Moby(Moby *self);

static __inline__ int RandomInt(int count)
{
    return (float)rand() * (1.0f / 2147483648.0f) * (float)count;
}

int OmniKeyController_UpdateProngs_DropTile__FP4MobyP12OmniKeyProngP11OmniKeyTile(Moby *self,
    OmniKeyProng *prong, OmniKeyTile *tile)
{
    ControllerParams *params = self->params;
    ControllerState *state = self->state;
    int column;
    int outside;

    if (tile->unk_15)
        tile->unk_15 = 0;
    else
        state->unk_AF0 = 0;
    state->lastType = tile->type;
    prong->state = 4;
    prong->timer = 25;

    column = state->cursor + prong->column;
    outside = column < 0 || column >= params->stackCount;
    if (outside) {
        OmniKeyStack *stack;
        int lowest;
        int best;
        int i;

        state->score += 25;
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
            &D_L04_003D14C0, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        if (prong->hasExtraTile)
            state->score += 25;
        if (tile->unk_0D)
            return 1;

        best = -1;
        lowest = 9999;
        for (i = 0; i < params->stackCount; i++) {
            const OmniKeyStack *candidate = &state->stacks[i];
            int total = candidate->count + candidate->height;

            if (total < lowest) {
                unsigned int type = prong->hasExtraTile ? prong->extraTile.type : tile->type;

                if (type != candidate->tiles[0].type) {
                    lowest = total;
                    best = i;
                }
            }
        }
        if (best == -1) {
            tile->type = OmniKeyTile_GetRandomTexture__FUi(tile->type);
            best = RandomInt(params->stackCount);
        }

        stack = &state->stacks[best];
        if (prong->hasExtraTile) {
            if (stack->count >= 6 - stack->height) {
                OmniKeyController_PuzzleFailed__FP4Moby(self);
                return 0;
            }
        } else {
            if (stack->count >= 7 - stack->height) {
                OmniKeyController_PuzzleFailed__FP4Moby(self);
                return 0;
            }
        }

        OmniKeyTile_ResetTile__FP11OmniKeyTilebN31(&prong->tile, 1, 1, 0, 0);
        OmniKeyTile_CalculatePosition__FP4MobyP11OmniKeyTileii(self, &prong->tile, 0, best);
        if (prong->hasExtraTile) {
            OmniKeyTile_ResetTile__FP11OmniKeyTilebN31(&prong->extraTile, 1, 1, 0, 0);
            OmniKeyTile_CalculatePosition__FP4MobyP11OmniKeyTileii(self, &prong->extraTile, 1, best);
        }

        if (stack->count == 0) {
            stack->tiles[0] = prong->tile;
            stack->count = 1;
            if (prong->hasExtraTile) {
                stack->tiles[1] = prong->extraTile;
                stack->count = 2;
            }
        } else if (prong->hasExtraTile) {
            int row;

            stack->count += 2;
            for (row = stack->count - 1; row >= 2; row--) {
                OmniKeyTile *below = &stack->tiles[row - 2];

                stack->tiles[row] = *below;
                OmniKeyTile_CalculatePosition__FP4MobyP11OmniKeyTileii(self, &stack->tiles[row], row, best);
            }
            stack->tiles[0] = prong->tile;
            stack->tiles[1] = prong->extraTile;
        } else {
            int row;

            stack->count++;
            for (row = stack->count - 1; row > 0; row--) {
                OmniKeyTile *below = &stack->tiles[row - 1];

                stack->tiles[row] = *below;
                OmniKeyTile_CalculatePosition__FP4MobyP11OmniKeyTileii(self, &stack->tiles[row], row, best);
            }
            stack->tiles[0] = prong->tile;
        }
    } else {
        OmniKeyStack *stack = &state->stacks[column];

        if (prong->hasExtraTile) {
            if (stack->count >= 9 - stack->height) {
                OmniKeyController_PuzzleFailed__FP4Moby(self);
                return 0;
            }
            stack->tiles[stack->count++] = prong->tile;
            stack->tiles[stack->count++] = prong->extraTile;
        } else {
            if (stack->count >= 8 - stack->height) {
                OmniKeyController_PuzzleFailed__FP4Moby(self);
                return 0;
            }
            stack->tiles[stack->count++] = prong->tile;
        }
    }
    return 1;
}
