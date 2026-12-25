/* OmniKeyController_StartMinigame__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the tile minigame: sets up a new game, switches the controls and the game
 * mode over to it, removes old particles and quietens the sounds of the level.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
} Moby;

extern int D_L04_0028AAC0;                  /* number of live particles */
extern void OmniKeyController_StartNewGame__FP4Moby(Moby *self);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern void SOUND_PauseAll__Fb(int pause);
extern void LevelMusic_SetAmbientScale__Ff(float scale);

void OmniKeyController_StartMinigame__FP4Moby(Moby *self)
{
    OmniKeyController_StartNewGame__FP4Moby(self);
    self->mode = 1;
    CONTROLLER_SetActiveContext__FUi(0x80);
    UPDATE_SetGameMode__F14GAME_MODE_LISTUi(11, (unsigned int)self);
    D_L04_0028AAC0 = 0;
    SOUND_PauseAll__Fb(1);
    LevelMusic_SetAmbientScale__Ff(0.4f);
}
