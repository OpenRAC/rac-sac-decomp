/* _$_6ApePVS -- 136 bytes. FE.REL 0x0AF908 (31 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: always-true test (null test on the address of an array
 * member):: if (self->regions != 0) { p = self->regions + 32; while
 * (...)... }. Without it: first difference at body byte 0x8, 13 word(s)
 * differ (0/31 placements exact).
 *
 * Destructor: restores the class virtual table, destroys the embedded array
 * of 32 PVS regions from last to first, then runs the base object
 * destructor.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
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
