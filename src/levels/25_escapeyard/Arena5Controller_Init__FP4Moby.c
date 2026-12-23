/* Arena5Controller_Init__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the controller's state, sets the arena's destination level and
 * movies, and publishes the controller moby.
 */

typedef struct ControllerState {
    int unk_00;                 /* 0x00 */
    int unk_04;                 /* 0x04 */
    char pad_08[0x8];
    int unk_10;                 /* 0x10 */
    unsigned char unk_14[12];   /* 0x14 */
} ControllerState;

typedef struct Moby {
    char pad_00[0x58];
    ControllerState *state;     /* 0x58 */
} Moby;

extern char g_skillPointTempData[];
extern Moby *D_L25_0029977C;
extern void Arena_Init__FP4Moby(Moby *self);
extern void Arena_SetLevelToLoad__FUi(unsigned int level);
extern void Arena_SetEnterMovie__FUi(unsigned int movie);
extern void Arena_SetExitMovie__FUi(unsigned int movie);

int Arena5Controller_Init__FP4Moby(Moby *self)
{
    ControllerState *state = self->state;
    int i;

    state->unk_00 = 0;
    state->unk_04 = 0;
    state->unk_10 = 0;
    Arena_Init__FP4Moby(self);
    Arena_SetLevelToLoad__FUi(26);
    Arena_SetEnterMovie__FUi(0);
    Arena_SetExitMovie__FUi(15);
    for (i = 0; i < 12; i++) {
        state->unk_14[i] = 0;
    }
    D_L25_0029977C = self;
    g_skillPointTempData[12] = 0;
    g_skillPointTempData[13] = 0;
    return 1;
}
