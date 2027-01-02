/* QWARK_StateUpdate__FP6PLAYER -- 76 bytes.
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
    char pad_000[0xAB8];
    StateMachine states;            /* 0xAB8 */
    char pad_AC0[0xC40 - 0xAB8 - sizeof(StateMachine)];
    StateMachine unk_C40;           /* 0xC40 */
} PLAYER;

extern void Update__12StateMachinef(StateMachine *self, float dt);

void QWARK_StateUpdate__FP6PLAYER(PLAYER *player)
{
    float dt = 1.0f / 50.0f;

    Update__12StateMachinef(&player->states, dt);
    Update__12StateMachinef(&player->unk_C40, dt);
}
