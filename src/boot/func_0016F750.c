/* func_0016F750 -- 192 bytes.
 *
 * A function of the boot executable at 0x0016F750; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_00151518 with its own arguments and, when that returns 0, passes
 * the four arguments on to virtual function 43 of every member of the group.
 * Returns the error of the first call or 0; the results of the members are
 * ignored.
 */

typedef struct {
    short delta;
    short index;
    int (*func)(void *self, unsigned int start, int startUnit, unsigned int end, int endUnit);
} VirtualEntry;

typedef struct {
    char pad_000[0x130];
    VirtualEntry *vtable; /* 0x130 */
} Member;

typedef struct {
    char pad_00[0xA4];
    int memberCount;     /* 0xA4 */
    Member *members[16]; /* 0xA8, up to the next known field */
} Group;

extern int func_00151518(Group *self, unsigned int start, int startUnit, unsigned int end, int endUnit);

int func_0016F750(Group *self, unsigned int start, int startUnit, unsigned int end, int endUnit)
{
    int result;
    int i;

    result = func_00151518(self, start, startUnit, end, endUnit);
    if (result) {
        return result;
    }
    for (i = 0; i < self->memberCount; i++) {
        Member *member = self->members[i];

        member->vtable[43].func((char *)member + member->vtable[43].delta, start, startUnit, end, endUnit);
    }
    return 0;
}
