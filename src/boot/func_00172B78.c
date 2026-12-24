/* func_00172B78 -- 112 bytes.
 *
 * A function of the boot executable at 0x00172B78; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Picks a number from the flags of the properties (0x20 gives 1, 0x40
 * gives 2, 0x80 gives 3, anything else 0) and calls func_0014B848 with it,
 * returning its result. Returns 37 if the properties are null and 0 if no
 * channel is attached.
 */

struct Group {
    char pad_000[0x258];
};

struct System {
    char pad_000[0xA88];
    struct Group group;         /* 0xA88 */
};

struct Channel {
    char pad_00[0x20];
    int index;                  /* 0x20 */
};

struct Object {
    struct System *system;      /* 0x00 */
    char pad_04[8];
    struct Channel *channel;    /* 0x0C */
};

struct Properties {
    char pad_00[0x44];
    unsigned int flags;         /* 0x44 */
};

extern int func_0014B848(struct Group *group, unsigned int index, int channel,
                         struct Properties *properties, void **data);

int func_00172B78(struct Object *self, struct Properties *properties)
{
    int slot;

    if (properties == 0)
        return 37;
    if (self->channel == 0)
        return 0;

    slot = properties->flags & 0x20 ? 1
             : properties->flags & 0x40 ? 2
             : properties->flags & 0x80 ? 3 : 0;
    return func_0014B848(&self->system->group, slot,
                         self->channel->index, properties, 0);
}
