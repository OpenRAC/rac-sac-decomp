/* Begin__10NoWalkFall -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a fall that the player does not walk into: blends into the strafe animation the player already
 * has and picks the ones for the fall.
 *
 * SetAnim notes the animation before it starts it, as PLAYER_SetStrafeAnimFirst does. Here it is the one
 * already noted, so the store does nothing and the compiler removes it. The retail code shows it only in
 * one more copy of the animation from register to register in front of the call.
 */

typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x0260 */
    char pad_264[0x158];
    int strafeAnim;                         /* 0x03BC */
    char pad_3C0[0xE31];
    unsigned char fallState;                /* 0x11F1 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                         /* 0x10 */
} StateMachine;

typedef struct NoWalkFall {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NoWalkFall;

typedef struct StrafeAnimations {
    int first;                              /* 0x00 */
} StrafeAnimations;

extern const StrafeAnimations D_L01_002AB4B8;
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int animation, float time, int loop, int force, float speed);
extern void PLAYER_SetStrafeAnim__FP6PLAYERPC16StrafeAnimations(PLAYER *player, const StrafeAnimations *animations);

static __inline__ void SetAnim(PLAYER *player, int animation)
{
    if (animation != 4) {
        player->strafeAnim = animation;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, player->strafeAnim, 0.15f, 0, 1, 0.0f);
    }
}

void Begin__10NoWalkFall(NoWalkFall *self)
{
    PLAYER *player = self->machine->player;

    SetAnim(player, player->strafeAnim);
    PLAYER_SetStrafeAnim__FP6PLAYERPC16StrafeAnimations(player, &D_L01_002AB4B8);
    player->fallState = 0;
}
