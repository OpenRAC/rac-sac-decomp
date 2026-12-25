/* Begin__18ClankSuperKickFall -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the fall after a super kick by blending to its animation.
 */

typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x158];
    unsigned int anim;              /* 0x3BC */
    char pad_3C0[0xE31];
    unsigned char unk_11F1;         /* 0x11F1 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void PlayAnim(PLAYER *player, unsigned int anim, float blend)
{
    player->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, anim, blend, 0, 1, 0.0f);
}

void Begin__18ClankSuperKickFall(State *self)
{
    PLAYER *player = self->machine->player;

    PlayAnim(player, 0x6F, 0.15f);
    player->unk_11F1 = 0;
}
