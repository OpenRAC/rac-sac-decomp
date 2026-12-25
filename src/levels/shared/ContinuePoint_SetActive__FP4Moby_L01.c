/* ContinuePoint_SetActive__FP4Moby -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a moby the active continue point, stores it as the level's respawn place
 * and, for one playable character, remembers the current monocle mark.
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

extern Moby *D_L01_0026B608;
extern ActivePlayer g_pActivePlayer;

extern void LEVEL_SetContinuePoint__FPC7MATRIX4UcUib(const void *matrix, unsigned char index, unsigned int door, int showMessage);
extern int HoloMonocleMark_GetMark__Fv(void);

void ContinuePoint_SetActive__FP4Moby(Moby *moby)
{
    ContinuePointParams *params = moby->params;
    ContinuePointState *state = moby->state;

    D_L01_0026B608 = moby;
    LEVEL_SetContinuePoint__FPC7MATRIX4UcUib(moby, params->index, 0, 1);
    moby->flags &= ~0x200000;
    if (g_pActivePlayer.player->moby->type->id == 0x9B5CFBD6) {
        state->mark = HoloMonocleMark_GetMark__Fv();
    }
    state->activated = 1;
}
