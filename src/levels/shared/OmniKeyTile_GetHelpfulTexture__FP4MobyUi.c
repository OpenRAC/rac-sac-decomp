/* OmniKeyTile_GetHelpfulTexture__FP4MobyUi -- 584 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the texture of the next tile. The fuller the board, the likelier a
 * random texture; otherwise the columns are searched from a random one for
 * a top tile whose texture helps the player.
 */

#define RAND_SCALE (1.0f / 2147483648.0f)

typedef struct OmniKeyTile {
    int kind;                   /* 0x00 */
} OmniKeyTile;

typedef struct OmniKeyParams {
    int num_columns;            /* 0x00 */
} OmniKeyParams;

typedef struct OmniKeyState {
    char pad_000[0xAFC];
    int last_texture;           /* 0xAFC */
} OmniKeyState;

typedef struct Moby {
    char pad_00[0x54];
    OmniKeyParams *params;      /* 0x54 */
    OmniKeyState *state;        /* 0x58 */
} Moby;

extern int rand(void);
extern OmniKeyTile *OmniKeyController_GetTopMostTile__FP4Mobyi(Moby *moby, int column);
extern int OmniKeyController_GetTotalNumTiles__FP4Moby(Moby *moby);
extern int OmniKeyController_GetTextureInKey__FP4Moby(Moby *moby);
extern unsigned int OmniKeyTile_GetRandomTexture__FUi(unsigned int exclude);

static __inline__ int RandomInt(int limit)
{
    return (int)(rand() * RAND_SCALE * limit);
}

/* The bool result of a method. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ int IsNot(int kind, int other)
{
    return kind != other;
}

/* Tells whether there is a tile and it is not one of the two special kinds. */
static __inline__ Bool IsPlainTile(OmniKeyTile *tile)
{
    Bool result;

    result.value = tile != 0 && IsNot(tile->kind, 0xB6) && IsNot(tile->kind, 0xB5);
    return result;
}

int OmniKeyTile_GetHelpfulTexture__FP4MobyUi(Moby *moby, unsigned int column)
{
    OmniKeyParams *params = moby->params;
    OmniKeyState *state = moby->state;
    OmniKeyTile *top = OmniKeyController_GetTopMostTile__FP4Mobyi(moby, column);
    int num_tiles = OmniKeyController_GetTotalNumTiles__FP4Moby(moby);
    float chance;
    int few_tiles;
    int start;
    int i;

    if (num_tiles <= 10) {
        chance = 1.0f;
    } else if (num_tiles >= 25) {
        chance = 0.5f;
    } else {
        float fill = num_tiles - 10;

        fill = fill / 15.0f;
        chance = (1.0f - fill) * 0.5f + 0.5f;
    }

    if (rand() * RAND_SCALE > chance) {
        if (top != 0)
            return OmniKeyTile_GetRandomTexture__FUi(top->kind);
        return OmniKeyTile_GetRandomTexture__FUi(0);
    }

    few_tiles = num_tiles < 7;
    start = RandomInt(params->num_columns);
    i = start;
    do {
        OmniKeyTile *tile = OmniKeyController_GetTopMostTile__FP4Mobyi(moby, i);

        if (IsPlainTile(tile).value) {
            if (few_tiles) {
                int texture = OmniKeyController_GetTextureInKey__FP4Moby(moby);

                if (texture == -1) {
                    if (state->last_texture != tile->kind)
                        return tile->kind;
                } else if (texture != tile->kind) {
                    return tile->kind;
                }
            } else if (i != column) {
                if (top == 0 || top->kind != tile->kind)
                    return tile->kind;
            }
        }
        i++;
        if (i == params->num_columns)
            i = 0;
    } while (i != start);

    if (top != 0)
        return top->kind;
    return OmniKeyTile_GetRandomTexture__FUi(0);
}
