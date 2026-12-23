/* OmniKeyController_UpdateProngs_Animate__FP4MobyP12OmniKeyProngP11OmniKeyTile -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Slides a tile, and the extra one that travels with it, towards the column of
 * its prong; when it arrives the prong goes on to its next state.
 */

typedef struct OmniKeyTile {
    int kind;                       /* 0x00 */
    float x;                        /* 0x04 */
    float y;                        /* 0x08 */
    unsigned char unk_0C;           /* 0x0C */
    char pad_0D[0xB];
} OmniKeyTile;

typedef struct OmniKeyProng {
    OmniKeyTile tile;               /* 0x00 */
    OmniKeyTile extraTile;          /* 0x18 */
    int state;                      /* 0x30 */
    char pad_34[4];
    int column;                     /* 0x38 */
    float offset;                   /* 0x3C */
    float speed;                    /* 0x40 */
    int height;                     /* 0x44 */
    unsigned char hasExtraTile;     /* 0x48 */
} OmniKeyProng;

typedef struct OmniKeyParams {
    int nStacks;                    /* 0x00 */
    int nProngs;                    /* 0x04 */
} OmniKeyParams;

typedef struct Moby {
    char pad_00[0x54];
    OmniKeyParams *params;          /* 0x54 */
} Moby;

extern float OmniKeyProng_GetPosX__FP4Mobyf(Moby *moby, float column);

void OmniKeyController_UpdateProngs_Animate__FP4MobyP12OmniKeyProngP11OmniKeyTile(
    Moby *self, OmniKeyProng *prong, OmniKeyTile *tile)
{
    OmniKeyParams *params = self->params;
    int start;
    int target;

    prong->offset -= prong->speed;
    start = OmniKeyProng_GetPosX__FP4Mobyf(self, (float)(params->nProngs - 1)) + 65.0f;
    tile->x = (float)start + prong->offset;
    if (prong->hasExtraTile)
        prong->extraTile.x = tile->x + 20.0f + 5.0f;
    target = OmniKeyProng_GetPosX__FP4Mobyf(self, (float)prong->column);
    if (tile->x <= (float)target) {
        tile->x = (float)target;
        prong->state = prong->hasExtraTile ? 3 : 2;
    }
}
