/* func_00172A70 -- 260 bytes.
 *
 * A function of the boot executable at 0x00172A70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Counts which of the four flags 0x10 to 0x80 of the properties are set,
 * then calls func_0014B998 for each of them, or for number 0 if none is
 * set. An error is returned only when at most one flag is set. Returns 37
 * if the properties are null and 0 if no channel is attached.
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

extern int func_0014B998(struct Group *group, int index, int channel,
                         const struct Properties *properties, void *data);

int func_00172A70(struct Object *self, struct Properties *properties)
{
    int count;
    int i;
    int result;

    if (properties == 0)
        return 37;
    if (self->channel == 0)
        return 0;

    count = 0;
    for (i = 0; i < 4; i++) {
        if (properties->flags & (0x10 << i))
            count++;
    }
    for (i = 0; i < 4; i++) {
        if ((properties->flags & (0x10 << i)) || (count == 0 && i == 0)) {
            result = func_0014B998(&self->system->group, i,
                                   self->channel->index, properties, 0);
            if (count < 2 && result != 0)
                return result;
        }
    }
    return 0;
}
