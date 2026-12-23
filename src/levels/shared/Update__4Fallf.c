/* Update__4Fallf -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the fall: lets the remaining lift run out once the player is no longer
 * rising and kills the player after six seconds in the air.
 */

typedef struct State {
    char pad_00[0x10];
} State;

typedef struct StrafeAnimations StrafeAnimations;

typedef struct PLAYER {
    char pad_000[0xB0];
    float speedY;                   /* 0x00B0 */
    char pad_0B4[0x1108];
    float lift;                     /* 0x11BC */
} PLAYER;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    void *owner;                    /* 0x0C */
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct Fall {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    float time;                     /* 0x0C */
} Fall;

extern const StrafeAnimations D_L01_002AB4B8;
extern void CLANK_KillPlayer__FP6PLAYER13PLR_KILL_TYPE(PLAYER *player, int type);
extern void SharedUpdate__4FallfPC16StrafeAnimations(Fall *self, float dt, const StrafeAnimations *anims);

void Update__4Fallf(Fall *self, float dt)
{
    PLAYER *player = self->machine->player;

    if (player->speedY <= 0.0f && player->lift > 0.0f) {
        player->lift -= 0.00005f;
        if (player->lift < 0.0f)
            player->lift = 0.0f;
    }
    self->time += dt;
    if (self->time > 6.0f)
        CLANK_KillPlayer__FP6PLAYER13PLR_KILL_TYPE(self->machine->player, 1);
    SharedUpdate__4FallfPC16StrafeAnimations(self, dt, &D_L01_002AB4B8);
}
