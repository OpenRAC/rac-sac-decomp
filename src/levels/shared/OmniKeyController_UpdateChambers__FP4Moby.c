/* OmniKeyController_UpdateChambers__FP4Moby -- 1132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the falling tiles of every chamber of the OmniKey minigame, removes
 * matching pairs and the tiles hit by a bomb, lets the other tiles land, and
 * reports when the puzzle is solved or failed.
 */

typedef struct { float x, y; } VEC2;
typedef struct { float x, y, z; } VEC3;

typedef struct SoundHandle {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

typedef struct OmniKeyTile {
    int kind;                               /* 0x00 */
    VEC2 pos;                               /* 0x04 */
    unsigned char landed;                   /* 0x0C */
    unsigned char bomb;                     /* 0x0D */
    char pad_0E[6];
    unsigned char paired;                   /* 0x14 */
    char pad_15[3];
} OmniKeyTile;

typedef struct OmniKeyStack {
    int height;                             /* 0x00 */
    int count;                              /* 0x04 */
    OmniKeyTile tiles[9];                   /* 0x08 */
    int pairMatches;                        /* 0xE0 */
} OmniKeyStack;

typedef struct OmniKeyData {
    char pad_000[5];
    unsigned char swapPressed;              /* 0x005 */
    char pad_006[0x2B2];
    OmniKeyStack stacks[9];                 /* 0x2B8 */
    char pad_ABC[0x20];
    float fallSpeed;                        /* 0xADC */
    char pad_AE0[0x14];
    unsigned char doubleMatch;              /* 0xAF4 */
} OmniKeyData;

typedef struct OmniKeyParams {
    int nStacks;                            /* 0x00 */
    int nProngs;                            /* 0x04 */
} OmniKeyParams;

typedef struct Moby {
    char pad_00[0x54];
    OmniKeyParams *params;                  /* 0x54 */
    OmniKeyData *data;                      /* 0x58 */
} Moby;

extern const SoundHandle D_L04_003D14A0;
extern const SoundHandle D_L04_003D14A8;
extern const SoundHandle D_L04_003D14B0;

extern int OmniKeyTile_GetLandingHeight__FP4Mobyii(Moby *self, int tile, int stack);
extern void OmniKeyController_DestroyAllTilesOfType__FP4MobyUi(Moby *self, unsigned int kind);
extern int OmniKeyController_GetTotalNumTiles__FP4Moby(Moby *self);
extern void OmniKeyController_TileLanded__FP4MobyUiUib(Moby *self, unsigned int stack, unsigned int tile, int matched);
extern void OmniKeyController_SpawnParticles__FPC4VEC216ParticleTextures(const VEC2 *pos, int texture);
extern void OmniKeyController_PuzzleSolved__FP4Moby(Moby *self);
extern void OmniKeyController_PuzzleFailed__FP4Moby(Moby *self);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);

void OmniKeyController_UpdateChambers__FP4Moby(Moby *self)
{
    OmniKeyParams *params = self->params;
    OmniKeyData *data = self->data;
    int n;
    int i;
    int k;

    for (n = 0; n < params->nStacks; n++) {
        OmniKeyStack *stack = &data->stacks[n];
        int swapped = 0;

        for (i = 0; i < stack->count; i++) {
            OmniKeyTile *tile = &stack->tiles[i];
            int landing;

            if (tile->landed) {
                continue;
            }
            if (!swapped && stack->tiles[i].paired && data->swapPressed
                && i + 1 < stack->count && stack->tiles[i + 1].paired) {
                int kind = stack->tiles[i].kind;

                swapped = 1;
                stack->tiles[i].kind = stack->tiles[i + 1].kind;
                stack->tiles[i + 1].kind = kind;
            }
            tile->pos.y += data->fallSpeed;
            landing = OmniKeyTile_GetLandingHeight__FP4Mobyii(self, i, n);
            if (tile->pos.y >= (float)landing) {
                if (tile->bomb) {
                    if (i == 0) {
                        stack->count = 0;
                    } else {
                        if (i != stack->count - 1) {
                            for (k = i - 1; k < stack->count - 1; k++) {
                                stack->tiles[k] = stack->tiles[k + 1];
                            }
                        }
                        stack->count--;
                        OmniKeyController_DestroyAllTilesOfType__FP4MobyUi(self, (stack->tiles + i - 1)->kind);
                        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L04_003D14B0, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                        if (OmniKeyController_GetTotalNumTiles__FP4Moby(self) == 0) {
                            OmniKeyController_PuzzleSolved__FP4Moby(self);
                            return;
                        }
                        continue;
                    }
                } else if (i > 0) {
                    if ((stack->tiles + i - 1)->kind == tile->kind || (stack->tiles + i - 1)->kind == 181) {
                        int more = 0;
                        const VEC2 *pos;
                        const VEC2 *prevPos;

                        if (i != stack->count - 1) {
                            for (k = i - 1; k < stack->count - 2; k++) {
                                stack->tiles[k] = stack->tiles[k + 2];
                            }
                            more = 1;
                        }
                        if (tile->paired) {
                            stack->pairMatches++;
                            if (stack->pairMatches == 2) {
                                data->doubleMatch = 1;
                                stack->pairMatches = 0;
                            }
                        } else {
                            stack->pairMatches = 0;
                        }
                        stack->count -= 2;
                        OmniKeyController_TileLanded__FP4MobyUiUib(self, n, i, 1);
                        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L04_003D14A8, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                        pos = &stack->tiles[i].pos;
                        prevPos = &(stack->tiles + i - 1)->pos;
                        OmniKeyController_SpawnParticles__FPC4VEC216ParticleTextures(pos, tile->kind);
                        OmniKeyController_SpawnParticles__FPC4VEC216ParticleTextures(prevPos, tile->kind);
                        if (OmniKeyController_GetTotalNumTiles__FP4Moby(self) == 0) {
                            OmniKeyController_PuzzleSolved__FP4Moby(self);
                            return;
                        }
                        if (!more) {
                            break;
                        }
                        i -= 2;
                        continue;
                    }
                    if (stack->count > 7 - stack->height) {
                        OmniKeyController_PuzzleFailed__FP4Moby(self);
                        return;
                    }
                }
                OmniKeyController_TileLanded__FP4MobyUiUib(self, n, i, 0);
                SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L04_003D14A0, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                tile->pos.y = (float)landing;
                tile->landed = 1;
                tile->paired = 0;
                stack->pairMatches = 0;
            }
        }
    }
}
