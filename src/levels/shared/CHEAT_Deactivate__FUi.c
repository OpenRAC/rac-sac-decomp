/* CHEAT_Deactivate__FUi -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the cheat's optional deactivate callback from the cheat table, then
 * clears the cheat's bit in the status word of the global state block.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_02A340.c.
 */

struct Ent {
    char pad00[0x10];
    void (*f10)(int);
};

struct Obj {
    char pad000[0x8E0];
    unsigned int f8E0;
};

extern struct Ent D_L01_00253EB0[];
extern struct Obj *pGV;

void CHEAT_Deactivate__FUi(unsigned int i)
{
    struct Ent *e;

    e = &D_L01_00253EB0[i];
    if (e->f10 != 0) {
        e->f10(0);
    }
    pGV->f8E0 &= ~(1U << i);
}
