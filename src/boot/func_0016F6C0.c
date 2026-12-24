/* func_0016F6C0 -- 144 bytes.
 *
 * A function of the boot executable at 0x0016F6C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_00152EC0 with its own arguments and, when that returns 0, passes
 * the value on to virtual function 41 of every member of the group. Returns
 * the error of the first call or 0; the results of the members are ignored.
 */

typedef struct {
    short delta;
    short index;
    int (*func)(void *self, int value);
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

extern int func_00152EC0(Group *self, int value);

int func_0016F6C0(Group *self, int value)
{
    int result;
    int i;

    result = func_00152EC0(self, value);
    if (result) {
        return result;
    }
    for (i = 0; i < self->memberCount; i++) {
        Member *member = self->members[i];

        member->vtable[41].func((char *)member + member->vtable[41].delta, value);
    }
    return 0;
}
