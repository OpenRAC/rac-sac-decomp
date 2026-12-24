/* func_00160F28 -- 132 bytes.
 *
 * A function of the boot executable at 0x00160F28; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Puts a channel into the group at index, sets the group as its owner and
 * returns the result of its method 5, called with the index, two values of the
 * group and the last argument. Returns 37 without a channel or for an index out
 * of range.
 */

typedef struct Method {
    short offset;    /* 0x00 */
    short index;     /* 0x02 */
    int (*call)();   /* 0x04 */
} Method;

typedef struct Group Group;

typedef struct Channel {
    char pad_00[0x08];
    Group *group;     /* 0x08 */
    char pad_0C[0x40];
    Method *methods;  /* 0x4C */
} Channel;

struct Group {
    int unk_00;
    int count;           /* 0x04 */
    int unk_08;
    int field_0C;        /* 0x0C */
    int field_10;        /* 0x10 */
    Channel **channels;  /* 0x14 */
};

int func_00160F28(Group *self, int index, Channel *channel, int value)
{
    Channel *entry;

    if (!channel || index < 0 || index >= self->count) return 37;
    self->channels[index] = channel;
    self->channels[index]->group = self;
    entry = self->channels[index];
    return entry->methods[5].call((char *)entry + entry->methods[5].offset, index,
                                    self->field_0C, self->field_10, value);
}
