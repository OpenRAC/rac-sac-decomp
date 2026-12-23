/* GBNavArea_RemoveBot__FP4Moby -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the navigation area that holds the bot, puts the bot back on the outer
 * mesh and takes it out of the area.
 */

typedef struct NavAreaState {
    unsigned int innerMesh;                 /* 0x00 */
    unsigned int outerMesh;                 /* 0x04 */
    unsigned int bots;                      /* 0x08, one bit per bot */
} NavAreaState;

struct Moby;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;                     /* 0x0C */
    char pad_10[0x2C];
    unsigned int numMobys;                  /* 0x3C */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    char pad_44[0x14];
    NavAreaState *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0x18];
} Moby;

extern MobyType *D_L20_00206B3C;

extern int GadgetBot_SwitchNavMesh__FP4MobyUi(Moby *bot, unsigned int mesh);

void GBNavArea_RemoveBot__FP4Moby(Moby *bot)
{
    if (D_L20_00206B3C != 0) {
        unsigned int bit = 1 << (bot - bot->type->mobys);
        unsigned int i;

        for (i = 0; i < D_L20_00206B3C->numMobys; i++) {
            Moby *area = &D_L20_00206B3C->mobys[i];

            if (area->flags & 1) {
                NavAreaState *state = area->state;

                if (state->bots & bit) {
                    if (GadgetBot_SwitchNavMesh__FP4MobyUi(bot, state->outerMesh)) {
                        state->bots &= ~bit;
                    }
                    return;
                }
            }
        }
    }
}
