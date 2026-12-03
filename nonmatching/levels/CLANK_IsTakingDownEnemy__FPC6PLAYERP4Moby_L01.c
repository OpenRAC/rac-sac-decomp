/* LEVEL1.REL 0x0C1AE8, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0C1B1F (92 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct Moby;

struct StateVtable {
    unsigned char prefix[0x50];
    short id_adjustment;
    int (*get_id)(const void *state);
};

struct State {
    unsigned char prefix[8];
    const struct StateVtable *vtable;
    unsigned char reserved[4];
    struct Moby *target;
};

struct Player {
    unsigned char prefix[0xAB8];
    const struct State *state;
};

int CLANK_IsTakingDownEnemy__FPC6PLAYERP4Moby(const struct Player *player, struct Moby *enemy)
{
    const struct State *state = player->state;
    const struct StateVtable *vtable = state->vtable;
    int id = vtable->get_id((const unsigned char *)state + vtable->id_adjustment);

    if (id == 0x259FB3)
        return state->target == enemy;
    return 0;
}
