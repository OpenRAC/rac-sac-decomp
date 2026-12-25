/* HoloKnuckleAkimbo_Spawn__FP4MobyP6PLAYER -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the second holo-knuckle and attaches it to the player. One part of
 * its model stays hidden until the gadget has reached its fourth level.
 */

struct PLAYER;

typedef struct AkimboState {
    struct PLAYER *player;          /* 0x00 */
} AkimboState;

typedef struct Moby {
    char pad_00[0x58];
    AkimboState *state;             /* 0x58 */
    char pad_5C[0x08];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x3B8];
    Moby *akimbo;                   /* 0x3B8 */
} PLAYER;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;             /* 0x5C */
} GadgetData;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const void *matrix, int n);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned char group, int visible);

Moby *HoloKnuckleAkimbo_Spawn__FP4MobyP6PLAYER(Moby *self, PLAYER *player)
{
    Moby *moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xD0EF843F, 0xD0EF843F, 0, 0);

    if (moby != 0) {
        moby->state->player = player;
        if (GADGET_GetData__FUi(14)->level < 3) {
            MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, 1, 0);
        }
        player->akimbo = moby;
        moby->flags |= 0x10;
    }
    return moby;
}
