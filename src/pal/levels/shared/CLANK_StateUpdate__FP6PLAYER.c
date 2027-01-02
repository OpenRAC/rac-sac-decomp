/* CLANK_StateUpdate__FP6PLAYER -- 76 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Advances both state machines of the player by one frame.
 */

typedef struct StateMachine {
    void *first;                    /* 0x00 */
    void *current;                  /* 0x04 */
} StateMachine;

typedef struct PLAYER {
    char pad_000[0xAB4];
    StateMachine states;            /* 0xAB4 */
    char pad_ABC[0xD40 - 0xAB4 - sizeof(StateMachine)];
    StateMachine unk_D40;           /* 0xD40 */
} PLAYER;

extern void Update__12StateMachinef(StateMachine *self, float dt);

void CLANK_StateUpdate__FP6PLAYER(PLAYER *player)
{
    float dt = 1.0f / 50.0f;

    Update__12StateMachinef(&player->states, dt);
    Update__12StateMachinef(&player->unk_D40, dt);
}
