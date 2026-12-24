/* func_00174D70 -- 100 bytes.
 *
 * A function of the boot executable at 0x00174D70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets or clears flag 0x1000 of the channel at index in the group at 0x28.
 * Returns 0, the error of func_00160FB0 when there is no such channel, or 10 when
 * the channel has flag 0x10 or 0x100.
 */

typedef struct Group Group;

typedef struct Channel {
    char pad_00[0x20];
    unsigned int flags;     /* 0x20 */
} Channel;

typedef struct Output {
    char pad_00[0x28];
    Group *group;           /* 0x28 */
} Output;

extern int func_00160FB0(Group *group, int index, Channel **channel);

int func_00174D70(Output *self, int index, int reserve)
{
    Channel *channel;
    int result;

    result = func_00160FB0(self->group, index, &channel);
    if (result) return result;
    if (channel->flags & 0x110) return 10;
    if (reserve) {
        channel->flags |= 0x1000;
    } else {
        channel->flags &= ~0x1000;
    }
    return 0;
}
