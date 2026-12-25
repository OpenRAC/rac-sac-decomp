/* ContinuePoint_SetActive__FP4Moby -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a moby the active continue point, stores it as the level's respawn place
 * and, for one playable character, remembers the current monocle mark. Nothing
 * happens while the level's guard is inactive and the world's flag is not set.
 */

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id; /* 0x30 */
} MobyType;

typedef struct ContinuePointParams {
    char pad_00[0x8];
    unsigned char index; /* 0x08 */
    unsigned char once; /* 0x09 */
} ContinuePointParams;

typedef struct ContinuePointState {
    int mark; /* 0x00 */
    unsigned char activated; /* 0x04 */
    unsigned char disabled; /* 0x05 */
} ContinuePointState;

typedef struct Moby {
    char pad_00[0x40];
    struct MobyType *type; /* 0x40 */
    char pad_44[0x10];
    ContinuePointParams *params; /* 0x54 */
    ContinuePointState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby; /* 0x260 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player; /* 0x00 */
} ActivePlayer;

extern int G_levelId;
extern Moby *D_L07_0025AF58;
extern ActivePlayer g_pActivePlayer;

extern unsigned char Lvl03Guard_HasActivated__Fv(void);
extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern void LEVEL_SetContinuePoint__FPC7MATRIX4UcUib(const void *matrix, unsigned char index, unsigned int door, int showMessage);
extern int HoloMonocleMark_GetMark__Fv(void);

static __inline__ int GetWorld(int level)
{
    if (level != 0) {
        return (level - 1) / 3 + 1;
    }
    return 0;
}

static __inline__ unsigned int IsWorldFlagSet(int level, unsigned int bit)
{
    return GLOBAL_GetFlagBitU16__FUiUc((GetWorld(level) - 1) * 2, bit);
}

void ContinuePoint_SetActive__FP4Moby(Moby *moby)
{
    if (Lvl03Guard_HasActivated__Fv() || IsWorldFlagSet(G_levelId, 0)) {
        ContinuePointParams *params = moby->params;
        ContinuePointState *state = moby->state;

        D_L07_0025AF58 = moby;
        LEVEL_SetContinuePoint__FPC7MATRIX4UcUib(moby, params->index, 0, 1);
        moby->flags &= ~0x200000;
        if (g_pActivePlayer.player->moby->type->id == 0x9B5CFBD6) {
            state->mark = HoloMonocleMark_GetMark__Fv();
        }
        state->activated = 1;
    }
}
