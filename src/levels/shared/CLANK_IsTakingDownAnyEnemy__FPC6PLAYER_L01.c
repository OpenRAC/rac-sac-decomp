/* CLANK_IsTakingDownAnyEnemy__FPC6PLAYER -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether Clank's active state is the takedown, by its type identifier.
 */

#define TAKEDOWN_STATE_TYPE 0x259FB3

struct State;

typedef struct StateVtbl {
    char pad_00[0x50];
    short typeDelta; /* 0x50 */
    short typeIndex;
    int (*GetType)(struct State *self); /* 0x54 */
} StateVtbl;

typedef struct State {
    int unk_00;
    int unk_04;
    const StateVtbl *vtbl; /* 0x08 */
} State;

typedef struct PLAYER {
    char pad_000[0xAB8];
    State *state; /* 0xAB8 */
} PLAYER;

int CLANK_IsTakingDownAnyEnemy__FPC6PLAYER(const PLAYER *player)
{
    State *state = player->state;

    return state->vtbl->GetType((State *)((char *)state + state->vtbl->typeDelta)) == TAKEDOWN_STATE_TYPE;
}
