/* Timestep__13Tyranoid_Jeerf -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts up the time since the last jeer while the tyranoid has a slot in
 * its table and the slot's second flag is clear.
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

struct Tyranoid_Jeer {
    char pad_00[4];
    const struct StateMachine *machine; /* 0x04 */
    char pad_08[0xC];
    float elapsed;                  /* 0x14 */
};

extern void CountUpTimer__13ArenaBehaviorPff(struct Tyranoid_Jeer *self, float *timer, float elapsed);

static __inline__ int HasFlag(const struct TyranoidData *data, int bit)
{
    const struct Slot *slot = &data->table->slots[data->index];

    return (slot->flags >> bit) & 1;
}

void Timestep__13Tyranoid_Jeerf(struct Tyranoid_Jeer *self, float elapsed)
{
    const struct TyranoidData *data = self->machine->actor->data;

    if (data->table != 0 && data->index != 0xFF) {
        if (!HasFlag(data, 1))
            CountUpTimer__13ArenaBehaviorPff(self, &self->elapsed, elapsed);
    }
}
