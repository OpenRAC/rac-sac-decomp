/* Update__11FallToDeathf -- 252 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Continues the fall while the lift wears off, then fades the screen to black and
 * asks for a level restart once the screen is covered.
 */

typedef struct Moby {
    char pad_00[0x70];
    float timer;                            /* 0x70 */
} Moby;

typedef struct State {
    int field_00;                           /* 0x00 */
    struct StateMachine *machine;           /* 0x04 */
} State;

typedef struct PLAYER {
    char pad_000[0xB0];
    float verticalSpeed;                    /* 0xB0 */
    char pad_0B4[0x1AC];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x158];
    int animation;                          /* 0x3BC */
    char pad_3C0[0x7D8];
    State stateFall;                        /* 0xB98 */
    char pad_BA0[0x61C];
    float lift;                             /* 0x11BC */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *owner;                          /* 0x10 */
} StateMachine;

extern void SharedUpdate__4FallfPC16StrafeAnimations(State *self, float deltaTime, const void *animations);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer, unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);
extern void PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(PLAYER *player);

void Update__11FallToDeathf(State *self, float deltaTime)
{
    PLAYER *player = self->machine->owner;

    if (player->verticalSpeed <= 0.0f && player->lift > 0.0f) {
        player->lift -= 0.00005f;
        if (player->lift < 0.0f) {
            player->lift = 0.0f;
        }
    }
    SharedUpdate__4FallfPC16StrafeAnimations(&player->stateFall, deltaTime, 0);
    player->moby->timer -= 1.0f;
    if (player->moby->timer <= 0.0f) {
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 0x20, 0x20, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
            player->animation = 0;
            MOBY_SnapMobyAnim__FP4MobyUif(player->moby, 0, 0.0f);
            PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(player);
        }
    }
}
