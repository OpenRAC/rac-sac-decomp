/* Update__9GetHitAirf -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the player toward whoever hit him and runs the common fall update.
 */

typedef struct State {
    int unk_00;                     /* 0x00 */
    struct StateMachine *machine;   /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct PLAYER {
    char pad_000[0x294];
    float unk_294;                  /* 0x294 */
    char pad_298[0x900];
    State fall;                     /* 0xB98 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

struct StrafeAnimations;

extern void PLAYER_FaceDamager__FP6PLAYERff(PLAYER *player, float startTime, float speed);
extern void SharedUpdate__4FallfPC16StrafeAnimations(State *self, float dt, const struct StrafeAnimations *anims);

void Update__9GetHitAirf(State *self, float dt)
{
    PLAYER *player = self->machine->player;

    PLAYER_FaceDamager__FP6PLAYERff(player, 1.0f / 3.0f, player->unk_294);
    SharedUpdate__4FallfPC16StrafeAnimations(&player->fall, dt, 0);
}
