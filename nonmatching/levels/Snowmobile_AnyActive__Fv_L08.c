/* Snowmobile_AnyActive__Fv -- 88 bytes. LEVEL8.REL 0x0C7950 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xA; 8 of 22 words differ.
 * The table count and the zeroed active counter are swapped between two
 * argument registers compared with retail. Retail increments the counter in
 * the delay slot of the flag test, before the state test, and does the
 * count comparison in the loop tail. The compiled code fills the delay
 * slots differently, so the branch layout and several words in the loop
 * shift. This is register allocation with knock-on scheduling.
 *
 * Scans the table held in a module global for an active item (flag bit set)
 * whose state is 1, returning 1 for the first such item and 0 if none is
 * found.
 *
 * Reopen with a for loop over the item pointer in place of the do-while,
 * keeping the counter zeroed before the count is read as the attempt
 * already does, so the allocator may number the two values in the other
 * order.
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

extern struct AnyActiveTable *D_L08_001F0594;

int Snowmobile_AnyActive__Fv(void)
{
    struct AnyActiveTable *table = D_L08_001F0594;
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
