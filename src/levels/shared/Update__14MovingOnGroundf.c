/* Update__14MovingOnGroundf -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves Clank on the ground: follows the stick, keeps him from walking off an edge,
 * picks his speed from how far the stick is pushed and whether he wades, and plays
 * the fitting animation. When he has come to a stop the flag 0x100000 is cleared.
 *
 * Behind the animation the source tests whether he wades or the stick is pushed; nothing
 * reads the answer. The compiler removes the test, only the registers of the last
 * condition still show it.
 */

typedef struct PLAYER_GROUND_MOVES {
    float startSpeed;                       /* 0x00 */
    float endSpeed;                         /* 0x04 */
    unsigned int anim;                      /* 0x08 */
    char pad_0C[0xC];
    int transition;                         /* 0x18 */
} PLAYER_GROUND_MOVES;

typedef struct State State;

typedef struct CLANK {
    char pad_000[0x138];
    float speedTarget;                      /* 0x138 */
    char pad_13C[0x28];
    float stick;                            /* 0x164 */
    float groundSpeed;                      /* 0x168 */
    char pad_16C[0xF8];
    unsigned int flags;                     /* 0x264 */
    char pad_268[0x850];
    State *activeState;                     /* 0xAB8 */
} CLANK;

typedef struct StateMachine {
    char pad_00[0x10];
    CLANK *player;                          /* 0x10 */
} StateMachine;

struct State {
    int unk_00;
    StateMachine *machine;                  /* 0x04 */
};

extern PLAYER_GROUND_MOVES g_clank_gnd_move_spds[3];
extern PLAYER_GROUND_MOVES g_clankWadeSpeeds[2];
extern void CLANK_UpdateControlsNormal_Analog__FP5CLANK(CLANK *player);
extern void PLAYER_UpdateMovement__FP6PLAYER(CLANK *player);
extern void CLANK_PreventWalkoff__FP5CLANK(CLANK *player);
extern void CLANK_UpdateOnGround__FP5CLANK(CLANK *player);
extern void CLANK_UpdateWade__FP5CLANK(CLANK *player);
extern int PLAYER_FindAppropriateGroundAnim__FP6PLAYERPC19PLAYER_GROUND_MOVESffi(CLANK *player,
    const PLAYER_GROUND_MOVES *moves, float maxSpeed, float minSpeed, int index);

static __inline__ int HasFlag(const CLANK *player, int bit)
{
    return (player->flags >> bit) & 1;
}

void Update__14MovingOnGroundf(State *self, float time)
{
    CLANK *player = self->machine->player;
    unsigned int stopping;
    int ignored;

    player->flags |= 0x22;
    CLANK_UpdateControlsNormal_Analog__FP5CLANK(player);
    PLAYER_UpdateMovement__FP6PLAYER(player);
    CLANK_PreventWalkoff__FP5CLANK(player);
    CLANK_UpdateOnGround__FP5CLANK(player);
    if (player->activeState != self)
        return;
    if (player->stick < 0.1f)
        player->speedTarget = 0.0f;
    else if (player->flags & 0x100)
        player->speedTarget = g_clankWadeSpeeds[1].startSpeed;
    else if (player->stick < 1.0f)
        player->speedTarget = g_clank_gnd_move_spds[1].startSpeed;
    else
        player->speedTarget = g_clank_gnd_move_spds[2].startSpeed;
    if (player->flags & 0x100) {
        PLAYER_FindAppropriateGroundAnim__FP6PLAYERPC19PLAYER_GROUND_MOVESffi(player, g_clankWadeSpeeds,
            g_clankWadeSpeeds[1].endSpeed, g_clankWadeSpeeds[0].endSpeed, 1);
        CLANK_UpdateWade__FP5CLANK(player);
    } else {
        PLAYER_FindAppropriateGroundAnim__FP6PLAYERPC19PLAYER_GROUND_MOVESffi(player, g_clank_gnd_move_spds,
            g_clank_gnd_move_spds[2].endSpeed, g_clank_gnd_move_spds[0].endSpeed, -1);
    }
    stopping = player->flags & 0x100000;
    ignored = HasFlag(player, 8) || player->stick > 0.0f;
    if (stopping && player->groundSpeed <= 0.005f)
        player->flags &= ~0x100000;
}
