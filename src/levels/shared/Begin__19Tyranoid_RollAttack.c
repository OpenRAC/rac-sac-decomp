/* Begin__19Tyranoid_RollAttack -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets flag 0x10 of the tyranoid's slot and starts the rush attack.
 */

struct Slot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
};

struct Table {
    char pad_00[0x58];
    struct Slot *slots;             /* 0x58 */
};

struct TyranoidData {
    char pad_00[0x20];
    const struct Table *table;      /* 0x20 */
    char pad_24[0x1C];
    unsigned int index;             /* 0x40 */
};

struct Moby {
    char pad_00[0x58];
    const struct TyranoidData *data; /* 0x58 */
};

struct StateMachine {
    char pad_00[0x10];
    const struct Moby *actor;       /* 0x10 */
};

struct Tyranoid_RollAttack {
    char pad_00[4];
    const struct StateMachine *machine; /* 0x04 */
};

extern void Begin__15ArenaRushAttack(struct Tyranoid_RollAttack *self);

void Begin__19Tyranoid_RollAttack(struct Tyranoid_RollAttack *self)
{
    const struct TyranoidData *data = self->machine->actor->data;
    struct Slot *slot = &data->table->slots[data->index];

    slot->flags |= 0x10;
    Begin__15ArenaRushAttack(self);
}
