/* OmniKeyController_UpdateProngs_MergePair__FP4MobyP12OmniKeyProngP11OmniKeyTile -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Slides the extra tile of a prong towards the falling tile while that tile
 * drops, and stacks the two once they meet.
 */

typedef struct OmniKeyTile {
    int kind;                   /* 0x00 */
    float x;                    /* 0x04 */
    float y;                    /* 0x08 */
    char pad_0C[0xC];
} OmniKeyTile;

typedef struct OmniKeyProng {
    OmniKeyTile tile;           /* 0x00 */
    OmniKeyTile extraTile;      /* 0x18 */
    int state;                  /* 0x30 */
    int unk_34;                 /* 0x34 */
    int column;                 /* 0x38 */
    float mergeOffset;          /* 0x3C */
    float mergeSpeed;           /* 0x40 */
    int height;                 /* 0x44 */
    unsigned char hasExtraTile; /* 0x48 */
} OmniKeyProng;

typedef struct OmniKeyParams {
    int unk_00;
    int numColumns;             /* 0x04 */
} OmniKeyParams;

typedef struct Moby {
    char pad_00[0x54];
    OmniKeyParams *params;      /* 0x54 */
} Moby;

extern float OmniKeyProng_GetPosX__FP4Mobyf(Moby *moby, float column);

void OmniKeyController_UpdateProngs_MergePair__FP4MobyP12OmniKeyProngP11OmniKeyTile(
    Moby *self, OmniKeyProng *prong, OmniKeyTile *tile)
{
    float gap = 5.0f;
    OmniKeyParams *params = self->params;
    int right;
    float frames;

    prong->mergeOffset -= prong->mergeSpeed;
    right = (int)(OmniKeyProng_GetPosX__FP4Mobyf(self, (float)(params->numColumns - 1)) + 65.0f);
    prong->extraTile.x = (float)right + prong->mergeOffset + 20.0f + gap;
    tile->x = (float)(int)OmniKeyProng_GetPosX__FP4Mobyf(self, (float)prong->column);
    frames = 25.0f / prong->mergeSpeed;
    tile->y += 19.0f / frames;
    if (prong->extraTile.x <= tile->x) {
        prong->extraTile.x = tile->x;
        tile->y = prong->extraTile.y + 14.0f + gap;
        prong->state = 2;
    }
}
