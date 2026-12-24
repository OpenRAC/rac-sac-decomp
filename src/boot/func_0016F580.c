/* func_0016F580 -- 176 bytes.
 *
 * A function of the boot executable at 0x0016F580; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_00152818 with its own arguments and, when that returns 0, passes
 * the three floats on to virtual function 16 of every member of the group.
 * Returns the error of the first call or 0; the results of the members are
 * ignored.
 */

typedef struct {
    short delta;
    short index;
    int (*func)(void *self, float a, float b, float c);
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

extern int func_00152818(Group *self, float a, float b, float c);

int func_0016F580(Group *self, float a, float b, float c)
{
    int result;
    int i;

    result = func_00152818(self, a, b, c);
    if (result) {
        return result;
    }
    for (i = 0; i < self->memberCount; i++) {
        Member *member = self->members[i];

        member->vtable[16].func((char *)member + member->vtable[16].delta, a, b, c);
    }
    return 0;
}
