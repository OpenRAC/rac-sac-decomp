/* Init__17ArenaGBEnterTablePC18ArenaGBEnterConfigP8NavigateP5State -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the configuration of the state and clears the assigned place.
 */

struct ArenaGBEnterConfig;
struct Navigate;
struct State;
struct Moby;

typedef struct ArenaGBEnterTable {
    char pad_00[0xC];
    const struct ArenaGBEnterConfig *config; /* 0x0C */
    struct Navigate *navigate; /* 0x10 */
    struct Moby *controller; /* 0x14 */
    unsigned int slot; /* 0x18 */
    int field_1C; /* 0x1C */
    int field_20; /* 0x20 */
    struct State *nextState; /* 0x24 */
    unsigned char entered; /* 0x28 */
} ArenaGBEnterTable;

void Init__17ArenaGBEnterTablePC18ArenaGBEnterConfigP8NavigateP5State(ArenaGBEnterTable *self, const struct ArenaGBEnterConfig *config, struct Navigate *navigate, struct State *nextState)
{
    self->config = config;
    self->navigate = navigate;
    self->nextState = nextState;
    self->field_1C = 0;
    self->field_20 = 0;
    self->controller = 0;
    self->slot = 0;
    self->entered = 0;
}
