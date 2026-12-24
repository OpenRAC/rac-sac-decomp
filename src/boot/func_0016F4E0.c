/* func_0016F4E0 -- 160 bytes.
 *
 * A function of the boot executable at 0x0016F4E0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_001527B0 with its own arguments and, when that returns 0, passes
 * the two floats on to virtual function 14 of every member of the group.
 * Returns the error of the first call or 0; the results of the members are
 * ignored.
 */

typedef struct {
    short delta;
    short index;
    int (*func)(void *self, float a, float b);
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

extern int func_001527B0(Group *self, float a, float b);

int func_0016F4E0(Group *self, float a, float b)
{
    int result;
    int i;

    result = func_001527B0(self, a, b);
    if (result) {
        return result;
    }
    for (i = 0; i < self->memberCount; i++) {
        Member *member = self->members[i];

        member->vtable[14].func((char *)member + member->vtable[14].delta, a, b);
    }
    return 0;
}
