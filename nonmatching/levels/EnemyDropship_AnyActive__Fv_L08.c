/* EnemyDropship_AnyActive__Fv -- 88 bytes. LEVEL8.REL 0x0BDA00 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xA; 8 of 22 words differ.
 * The table count and loop counter are in swapped registers, and the
 * scheduling around the flag branch differs: in retail the counter
 * increment sits in the delay slot of the flag test, so it runs for every
 * item, and the bound compare comes after the state test; the compiled code
 * increments only for flagged items. Mismatch class: register allocation
 * plus loop counter placement.
 *
 * Scans the module's table of 0x80-byte items and returns 1 on the first
 * item whose flag bit 0 is set and whose state byte is 1, otherwise 0.
 *
 * Reopen with a counter that increments on every iteration (a plain index
 * compared with the count) rather than counting only flagged items, which
 * would also explain the delay-slot placement.
 */
struct AnyActiveItem {
    unsigned char pad_00[0x45];
    unsigned char state;                                  /* 0x45 */
    unsigned char pad_46[0x1E];
    unsigned int flags;                                   /* 0x64 */
};

struct AnyActiveTable {
    unsigned char pad_00[0x0C];
    unsigned char *items;                                 /* 0x0C */
    unsigned char pad_10[0x2C];
    unsigned int count;                                   /* 0x3C */
};

extern struct AnyActiveTable *D_L08_001F005C;

int EnemyDropship_AnyActive__Fv(void)
{
    struct AnyActiveTable *table = D_L08_001F005C;
    unsigned int active = 0;
    unsigned int count = table->count;
    unsigned char *item;

    if (count != 0) {
        item = table->items;
        do {
            if ((((struct AnyActiveItem *)item)->flags & 1) != 0) {
                active++;
                if (((struct AnyActiveItem *)item)->state == 1) {
                    return 1;
                }
            }
            item += 0x80;
        } while (active < count);
    }
    return 0;
}
