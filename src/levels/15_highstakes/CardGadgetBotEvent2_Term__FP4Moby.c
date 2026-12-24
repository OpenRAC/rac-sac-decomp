/* CardGadgetBotEvent2_Term__FP4Moby -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the gadget bot event: destroys its props, gives the camera back to the
 * player and starts the arena challenge that follows.
 */

typedef struct EventState {
    struct Moby *props[2]; /* 0x00 */
} EventState;

typedef struct Moby {
    char pad_00[0x58];
    EventState *state; /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby; /* 0x260 */
    unsigned int flags; /* 0x264 */
} PLAYER;

typedef struct MATRIX4 MATRIX4;

typedef MATRIX4 *(*CameraUpdate)(float *, float *, int, void *);

extern PLAYER *g_pActivePlayer;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void CAMDRIVER_EnableControl__Fb(int enable);
extern void CAMDRIVER_SetActiveCam__Fb(int on);
extern MATRIX4 *CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *, float *, int id, void *arg);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, CameraUpdate fn, void *arg);
extern void Lvl05CardGameController_PrepForArena__Fv(void);
extern void Lvl05CardGameController_End__Fv(void);
extern void HighStakesGBArena_StartChallenge__FiP4MobyPFv_v(int challenge, Moby *moby, void (*onEnd)(void));

void CardGadgetBotEvent2_Term__FP4Moby(Moby *self)
{
    EventState *state = self->state;
    PLAYER *player = g_pActivePlayer;

    if (state->props[0] != 0) {
        MOBY_DestroyMoby__FP4MobybN21(state->props[0], 1, 1, 1);
    }
    if (state->props[1] != 0) {
        MOBY_DestroyMoby__FP4MobybN21(state->props[1], 1, 1, 1);
    }
    CAMDRIVER_EnableControl__Fb(1);
    CAMDRIVER_SetActiveCam__Fb(1);
    player->flags |= 0x400;
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
        0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
    Lvl05CardGameController_PrepForArena__Fv();
    HighStakesGBArena_StartChallenge__FiP4MobyPFv_v(1, g_pActivePlayer->moby, Lvl05CardGameController_End__Fv);
}
