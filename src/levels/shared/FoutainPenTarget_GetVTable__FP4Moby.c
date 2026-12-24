/* FoutainPenTarget_GetVTable__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Searches a six-entry key table for the moby's key at 0x40 and returns the
 * matching 12-byte vtable entry, or 0 when no key matches.
 */

struct FoutainPenVEntry {
    unsigned char pad_00[0xC];
};

struct FoutainPenTargetMoby {
    unsigned char pad_00[0x40];
    int key_40;                 /* 0x40 */
};

extern int D_L01_003B1D48[];
extern struct FoutainPenVEntry D_L01_002ABFC0[];

void *FoutainPenTarget_GetVTable__FP4Moby(struct FoutainPenTargetMoby *self)
{
    int *keys = D_L01_003B1D48;
    struct FoutainPenVEntry *entry = D_L01_002ABFC0;
    int key = self->key_40;
    int i;

    for (i = 0; i < 6; i++) {
        if (key == keys[i]) {
            return entry;
        }
        entry++;
    }
    return 0;
}
