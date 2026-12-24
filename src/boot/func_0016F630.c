/* func_0016F630 -- 144 bytes.
 *
 * A function of the boot executable at 0x0016F630; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_001512C0 with its own arguments and, when that returns 0, passes
 * the mode bits on to virtual function 39 of every member of the group.
 * Returns the error of the first call or 0; the results of the members are
 * ignored.
 */

typedef struct {
    short delta;
    short index;
    int (*func)(void *self, unsigned int mode);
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

extern int func_001512C0(Group *self, unsigned int mode);

int func_0016F630(Group *self, unsigned int mode)
{
    int result;
    int i;

    result = func_001512C0(self, mode);
    if (result) {
        return result;
    }
    for (i = 0; i < self->memberCount; i++) {
        Member *member = self->members[i];

        member->vtable[39].func((char *)member + member->vtable[39].delta, mode);
    }
    return 0;
}
