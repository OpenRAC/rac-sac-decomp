/* Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the configuration of the entrance state and clears its spawn information.
 */

struct ArenaEnterConfig;
struct Navigate;
struct State;
struct Moby;

typedef struct ArenaEnter {
    char pad_00[0xC];
    unsigned char field_0C; /* 0x0C */
    const struct ArenaEnterConfig *config; /* 0x10 */
    struct Navigate *navigate; /* 0x14 */
    struct Moby *controller; /* 0x18 */
    unsigned int slot; /* 0x1C */
    struct Moby *spawner; /* 0x20 */
    int field_24; /* 0x24 */
    struct State *nextState; /* 0x28 */
} ArenaEnter;

void Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(ArenaEnter *self, const struct ArenaEnterConfig *config, struct Navigate *navigate, struct State *nextState, unsigned char flag)
{
    self->config = config;
    self->navigate = navigate;
    self->nextState = nextState;
    self->field_0C = flag;
    self->spawner = 0;
    self->field_24 = 0;
    self->controller = 0;
    self->slot = 0;
}
