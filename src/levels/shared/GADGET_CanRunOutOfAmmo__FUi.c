/* GADGET_CanRunOutOfAmmo__FUi -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether a gadget can run out of ammunition: gadget 0x14 never
 * does, any other gadget does when its definition carries a nonzero ammo amount.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0250E8.c.
 */

typedef struct GADGETDEF_s GADGETDEF_s;

struct GADGETDEF_s {
    unsigned char pad[0x40];
    unsigned int m_ammo;
};

extern GADGETDEF_s *GADGET_GetDataDef__FUi(unsigned int index);

int GADGET_CanRunOutOfAmmo__FUi(unsigned int index)
{
    if (index == 0x14)
        return 0;
    return GADGET_GetDataDef__FUi(index)->m_ammo != 0;
}
