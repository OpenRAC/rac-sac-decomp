/* func_0013DB98 -- 52 bytes.
 *
 * A function of the boot executable at 0x0013DB98; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_0013D050 for a group, with 0 as the second argument, unless it is
 * the one the system object holds at 0x8C0: then returns 36.
 */

typedef struct Group Group;
typedef struct System {
    char pad_000[0x8C0];
    Group *group;
} System;
struct Group {
    char pad_00[0x10];
    System *system;
};
extern int func_0013D050(Group *self, int releaseGroups);

int func_0013DB98(Group *self)
{
    if (self == self->system->group) return 36;
    return func_0013D050(self, 0);
}
