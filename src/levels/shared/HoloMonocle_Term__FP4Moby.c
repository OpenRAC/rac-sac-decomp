/* HoloMonocle_Term__FP4Moby -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts the holo monocle down: leaves first person, detaches the aim effect and
 * stops its sounds.
 */

typedef struct PLAYER PLAYER;

typedef struct Moby {
    char pad_00[0x48];
    void *sub;                      /* 0x48 */
    char pad_4C[0xC];
    struct MonocleState *state;     /* 0x58 */
} Moby;

typedef struct HoloMonocleAim {
    char pad_00[0x10];
} HoloMonocleAim;

typedef struct MonocleState {
    char pad_00[0xC];
    Moby *aimMoby;                  /* 0x0C */
    char pad_10[0x94];
    int zoomSound;                  /* 0xA4 */
    int scanSound;                  /* 0xA8 */
    char pad_AC[0x44];
    HoloMonocleAim aim;             /* 0xF0 */
} MonocleState;

extern PLAYER *g_pActivePlayer;
extern int G_invalidSoundHandle;

extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(PLAYER *player, int immediate);
extern void DetachEffect__14HoloMonocleAimP4Moby(HoloMonocleAim *self, Moby *moby);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void FIRSTPERSON_SetControlSpeedScaleCallback__FP6PLAYERPFP6PLAYER_f(PLAYER *player, float (*callback)(PLAYER *));

void HoloMonocle_Term__FP4Moby(Moby *self)
{
    PLAYER *player = g_pActivePlayer;
    MonocleState *state = self->state;

    if (FIRSTPERSON_IsActive__FP6PLAYER(player)) {
        FIRSTPERSON_ExitState__FP6PLAYERb(player, 1);
    }
    if (state->aimMoby != 0 && state->aimMoby->sub != 0) {
        DetachEffect__14HoloMonocleAimP4Moby(&state->aim, state->aimMoby);
    }
    if (state->zoomSound != G_invalidSoundHandle) {
        MOBY_StopSound__FUi(state->zoomSound);
    }
    if (state->scanSound != G_invalidSoundHandle) {
        MOBY_StopSound__FUi(state->scanSound);
    }
    FIRSTPERSON_SetControlSpeedScaleCallback__FP6PLAYERPFP6PLAYER_f(player, 0);
}
