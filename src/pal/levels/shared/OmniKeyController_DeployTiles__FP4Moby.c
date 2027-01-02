/* OmniKeyController_DeployTiles__FP4Moby -- 552 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts down to the next tile and then drops one from a random free prong inside
 * the board. A tile is either the special one or a helpful one, which is sometimes
 * hidden behind a second, random tile.
 */

/* One layer of a tile. */
typedef struct {
    unsigned int texture;           /* 0x00 */
    float x;                        /* 0x04 */
    float y;                        /* 0x08 */
    char pad_0C;
    unsigned char special;          /* 0x0D */
    char pad_0E[6];
    unsigned char visible;          /* 0x14 */
    char pad_15[3];
} OmniKeyTile;

typedef struct {
    OmniKeyTile front;              /* 0x00 */
    OmniKeyTile cover;              /* 0x18 */
    int phase;                      /* 0x30 */
    int unk_34;
    int column;                     /* 0x38 */
    int unk_3C;
    char pad_40[8];
    unsigned char covered;          /* 0x48 */
    char pad_49[3];
} TileSlot;

typedef struct {
    int column;                     /* 0x000 */
    unsigned char fast;             /* 0x004 */
    unsigned char fire;             /* 0x005 */
    char pad_006[2];
    TileSlot slots[9];              /* 0x008 */
    int deployTimer;                /* 0x2B4 */
    char pad_2B8[0x82C];
    float deployDelay;              /* 0xAE4 */
    int repeatTimer;                /* 0xAE8 */
    char pad_AEC[4];
    int introTimer;                 /* 0xAF0 */
    unsigned char dropSpecial;      /* 0xAF4 */
    unsigned char confirmQuit;      /* 0xAF5 */
} ControllerState;

typedef struct {
    int columns;                    /* 0x00 */
    int prongs;                     /* 0x04 */
} ControllerParams;

typedef struct {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    ControllerParams *params;       /* 0x54 */
    ControllerState *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct { float x, y, z; } VEC3;
typedef struct { unsigned int word_00, word_04; } SoundHandle;

extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern int rand(void);
extern void OmniKeyTile_ResetTile__FP11OmniKeyTilebN31(OmniKeyTile *tile, int a, int b, int special, int cover);
extern unsigned int OmniKeyTile_GetHelpfulTexture__FP4MobyUi(Moby *self, unsigned int column);
extern unsigned int OmniKeyTile_GetRandomTexture__FUi(unsigned int exclude);
extern int OmniKeyController_GetTotalNumTiles__FP4Moby(Moby *self);
extern const SoundHandle D_L04_003D1498;

static __inline__ float RandomFloat(void)
{
    return rand() * 4.65661287e-10f;
}

void OmniKeyController_DeployTiles__FP4Moby(Moby *self)
{
    ControllerState *state = self->state;
    ControllerParams *params = self->params;
    TileSlot *freeSlots[9];
    TileSlot *slot;
    int numFree;
    int column;
    int i;

    if (--state->deployTimer > 0) {
        return;
    }
    state->deployTimer = state->deployDelay;
    numFree = 0;
    for (i = 0; i < params->prongs; i++) {
        TileSlot *candidate = &state->slots[i];
        int position = i + state->column;

        if (position < params->columns && position >= 0 && candidate->phase == 0) {
            freeSlots[numFree++] = candidate;
        }
    }
    if (numFree > 0) {
        slot = freeSlots[(int)(RandomFloat() * numFree)];
        slot->phase = 1;
        slot->unk_3C = 0;
        slot->unk_34 = 0;
        OmniKeyTile_ResetTile__FP11OmniKeyTilebN31(&slot->front, 0, 0, state->dropSpecial, 0);
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L04_003D1498, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        column = slot->column + state->column;
        slot->front.y = 35.0f;
        if (slot->front.special) {
            state->dropSpecial = 0;
            slot->front.texture = 0xB5;
            slot->covered = 0;
        } else {
            slot->front.texture = OmniKeyTile_GetHelpfulTexture__FP4MobyUi(self, column);
            slot->covered = RandomFloat() < 6.0f / 25.0f && OmniKeyController_GetTotalNumTiles__FP4Moby(self) >= 7;
            if (slot->covered) {
                OmniKeyTile_ResetTile__FP11OmniKeyTilebN31(&slot->cover, 0, 0, 0, 1);
                slot->cover.texture = OmniKeyTile_GetRandomTexture__FUi(slot->front.texture);
                slot->cover.y = 35.0f;
                slot->front.visible = 1;
            }
        }
    }
}
