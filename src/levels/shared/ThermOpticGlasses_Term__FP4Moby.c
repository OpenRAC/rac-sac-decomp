/* ThermOpticGlasses_Term__FP4Moby -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the first person view, stops the ambient and zoom sounds of the
 * glasses and gives the controller back to the player.
 */

typedef struct PLAYER PLAYER;

typedef struct GlassesState {
    char pad_00[0x24];
    int ambientSound;                       /* 0x24 */
    int zoomSound;                          /* 0x28 */
} GlassesState;

typedef struct Moby {
    char pad_00[0x58];
    GlassesState *state;                    /* 0x58 */
} Moby;

extern PLAYER *g_pActivePlayer;
extern int G_invalidSoundHandle;
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(PLAYER *player, int immediate);
extern void FIRSTPERSON_SetControlSpeedScaleCallback__FP6PLAYERPFP6PLAYER_f(PLAYER *player, float (*callback)(PLAYER *));
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int CONTROLLER_GetActiveContext__Fv(void);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);

void ThermOpticGlasses_Term__FP4Moby(Moby *self)
{
    PLAYER *player = g_pActivePlayer;
    GlassesState *state = self->state;

    if (FIRSTPERSON_IsActive__FP6PLAYER(player))
        FIRSTPERSON_ExitState__FP6PLAYERb(player, 1);
    if (state->ambientSound != G_invalidSoundHandle)
        MOBY_StopSound__FUi(state->ambientSound);
    if (state->zoomSound != G_invalidSoundHandle)
        MOBY_StopSound__FUi(state->zoomSound);
    FIRSTPERSON_SetControlSpeedScaleCallback__FP6PLAYERPFP6PLAYER_f(player, 0);
    if (CONTROLLER_GetActiveContext__Fv() == 0x800)
        CONTROLLER_SetActiveContext__FUi(2);
}
