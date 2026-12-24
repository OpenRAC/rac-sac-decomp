/* func_00144E28 -- 28 bytes.
 *
 * A function of the boot executable at 0x00144E28; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the group of a channel. Returns 37 without a place for the result,
 * otherwise 0.
 */

typedef struct Group Group;
typedef struct Channel {
    char pad_00[0x90];
    Group *group;
} Channel;

int func_00144E28(Channel *self, Group **group)
{
    if (!group) return 37;
    *group = self->group;
    return 0;
}
