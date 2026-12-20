/* CHEAT_Activate__FUi -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the optional activation callback of the cheat entry, then sets the
 * cheat's bit in the active cheat word of the global variables block.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_02A2D8.c.
 */

typedef struct CHEAT_Entry {
    int pad_00[4];                  /* 0x00 */
    void (*callback)(int);          /* 0x10 */
} CHEAT_Entry;                      /* stride 0x14 */

typedef struct CHEAT_GV {
    unsigned int reserved_000[568]; /* 0x000 */
    unsigned int active_cheats;     /* 0x8E0 */
} CHEAT_GV;

extern CHEAT_Entry D_L01_00253EB0[];
extern CHEAT_GV *pGV;

void CHEAT_Activate__FUi(unsigned int cheat)
{
    CHEAT_Entry *entry = &D_L01_00253EB0[cheat];

    if (entry->callback != 0)
        entry->callback(1);
    pGV->active_cheats |= 1u << cheat;
}
