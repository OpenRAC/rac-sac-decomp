/* OmniKeyController_Update__FP4Mobyf -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of the omni key controller: while the game is on, runs the
 * level music, the input, the logic unless it is paused, and the drawing.
 */

struct MobyType;

typedef struct OmniKeyState {
    char pad_000[0xAF5];
    unsigned char paused;       /* 0xAF5 */
} OmniKeyState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    OmniKeyState *state;        /* 0x58 */
} Moby;

extern struct MobyType *MOBY_GetType__FUi(unsigned int id);
extern void LevelMusic_TypeUpdate__FP8MobyType(struct MobyType *type);
extern void OmniKeyController_Input__FP4Moby(Moby *moby);
extern void OmniKeyController_Logic__FP4Moby(Moby *moby);
extern void OmniKeyController_Draw__FP4Moby(Moby *moby);

void OmniKeyController_Update__FP4Mobyf(Moby *self, float dt)
{
    OmniKeyState *state = self->state;

    if (self->mode == 1) {
        LevelMusic_TypeUpdate__FP8MobyType(MOBY_GetType__FUi(0xF2CDB47F));
        OmniKeyController_Input__FP4Moby(self);
        if (!state->paused)
            OmniKeyController_Logic__FP4Moby(self);
        OmniKeyController_Draw__FP4Moby(self);
    }
}
