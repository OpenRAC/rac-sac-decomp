/* CanActivate__17ArenaGBEnterTable -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a place at the table has been assigned and not been taken yet.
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

static __inline__ int IsWaiting(const ArenaGBEnterTable *self)
{
    return !self->entered;
}

unsigned char CanActivate__17ArenaGBEnterTable(ArenaGBEnterTable *self)
{
    long long ready = 0;

    if (self->controller != 0 && self->slot != 0xFF) {
        ready = IsWaiting(self);
    }
    return ready;
}
