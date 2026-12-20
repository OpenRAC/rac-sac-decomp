/* FindPVS__11ApeInstanceb -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the instance's PVS region mask: a single region lookup when the
 * instance's 64-bit flag is set, otherwise a full region scan.
 */

struct ApeInstance {
    char pad_00[0x0A0];
    unsigned long long flags_0A0;   /* 0x0A0 */
    char pad_0A8[0x138 - 0x0A8];
    unsigned int pvs_mask_138;      /* 0x138 */
};

extern void *D_FE_00256994;
extern unsigned char *FindRegion__6ApePVSUi(void *pvs, unsigned int index);
extern unsigned int FindRegions__6ApePVSRC6ApeObj(void *pvs, struct ApeInstance *obj);

void FindPVS__11ApeInstanceb(struct ApeInstance *self, int flag)
{
    unsigned char *region;

    if (!D_FE_00256994)
        return;
    if (self->flags_0A0 & (1ULL << 49)) {
        if (!flag)
            return;
        region = FindRegion__6ApePVSUi(D_FE_00256994, self->pvs_mask_138);
        self->pvs_mask_138 = region ? (1 << *region) : 0;
    } else {
        self->pvs_mask_138 = FindRegions__6ApePVSRC6ApeObj(D_FE_00256994, self);
    }
}
