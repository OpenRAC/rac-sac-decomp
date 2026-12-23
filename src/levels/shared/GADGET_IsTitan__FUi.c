/* GADGET_IsTitan__FUi -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the gadget record at the given slot is a weapon (type 2)
 * whose upgrade level has reached 4. Slots past the table return 0.
 */

struct GadgetRecord {
    int pad_00;                         /* 0x00 */
    int type;                           /* 0x04: 1 gadget, 2 weapon, 3 item */
    char pad_08[0x54];
    unsigned int level;                 /* 0x5C: upgrade level */
    char pad_60[0x14];                  /* record size 0x74 */
};

extern struct GadgetRecord GADGET_g_GadgetList[];

int GADGET_IsTitan__FUi(unsigned int slot)
{
    if (slot < 0x28 && GADGET_g_GadgetList[slot].type == 2)
        return GADGET_g_GadgetList[slot].level >= 4;
    return 0;
}
