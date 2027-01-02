/* OmniKeyController_UpdateProngs_Merge__FP4MobyP12OmniKeyProngP11OmniKeyTile -- 304 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the tiles of a prong down its column; when the column lies outside the
 * board, notes the side and the shortest time left before a tile lands.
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
    int numChambers;            /* 0x00 */
} OmniKeyParams;

typedef struct OmniKeyState {
    int firstColumn;            /* 0x000 */
    char pad_004[0xAB8];
    unsigned char warnLeft;     /* 0xABC */
    unsigned char warnRight;    /* 0xABD */
    char pad_ABE[6];
    float warnTime;             /* 0xAC4 */
    char pad_AC8[0x18];
    float tileSpeed;            /* 0xAE0 */
} OmniKeyState;

typedef struct Moby {
    char pad_00[0x54];
    OmniKeyParams *params;      /* 0x54 */
    OmniKeyState *state;        /* 0x58 */
} Moby;

extern float OmniKeyProng_GetPosX__FP4Mobyf(Moby *moby, float column);
extern int OmniKeyProng_GetProngEndPoint__Fv(void);

static __inline__ int IsOutside(int column, const OmniKeyParams *params)
{
    return column < 0 || column >= params->numChambers;
}

void OmniKeyController_UpdateProngs_Merge__FP4MobyP12OmniKeyProngP11OmniKeyTile(
    Moby *self, OmniKeyProng *prong, OmniKeyTile *tile)
{
    OmniKeyState *state = self->state;
    OmniKeyParams *params = self->params;
    int column;

    tile->x = OmniKeyProng_GetPosX__FP4Mobyf(self, (float)prong->column);
    tile->y += state->tileSpeed;
    if (prong->hasExtraTile) {
        prong->extraTile.x = OmniKeyProng_GetPosX__FP4Mobyf(self, (float)prong->column);
        prong->extraTile.y += state->tileSpeed;
    }
    column = state->firstColumn + prong->column;
    if (IsOutside(column, params)) {
        float time;

        state->warnLeft = column < 0;
        state->warnRight = column >= params->numChambers;
        time = ((float)OmniKeyProng_GetProngEndPoint__Fv() - tile->y) / state->tileSpeed * (1.0f / 25.0f);
        if (time < state->warnTime)
            state->warnTime = time;
    }
}
