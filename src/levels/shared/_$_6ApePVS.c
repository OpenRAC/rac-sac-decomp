/* _$_6ApePVS -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor: restores the class virtual table, destroys the embedded array
 * of 32 PVS regions from last to first, then runs the base object destructor.
 * The original tests the address of the embedded array, which is never null,
 * before destroying its elements; the test is kept.
 */

struct ApePVSRegion {
    char pad_00[0x60];
};

struct ApePVS {
    char pad_00[0xC];
    const void *vtable;              /* 0x0C */
    char pad_10[0x10];
    struct ApePVSRegion regions[32]; /* 0x20 */
};

extern char _vt$6ApePVS[];

extern void _$_12ApePVSRegion(struct ApePVSRegion *self, int in_charge);
extern void _$_10ApeBaseObj(struct ApePVS *self, int in_charge);

void _$_6ApePVS(struct ApePVS *self, int in_charge)
{
    struct ApePVSRegion *p;

    self->vtable = _vt$6ApePVS;
    if (self->regions != 0) {
        p = self->regions + 32;
        while (self->regions != p) {
            p--;
            _$_12ApePVSRegion(p, 0);
        }
    }
    _$_10ApeBaseObj(self, in_charge);
}
