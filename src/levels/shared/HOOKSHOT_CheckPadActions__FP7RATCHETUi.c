/* HOOKSHOT_CheckPadActions__FP7RATCHETUi -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the pressed buttons end the hookshot: bits 0x10 and 0x80
 * always, bit 0x100 only while the global field at 0x42 is set. The player is
 * not used.
 */

typedef struct RATCHET RATCHET;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short unk_42;      /* 0x42 */
} GlobalVars;

extern GlobalVars *pGV;

int HOOKSHOT_CheckPadActions__FP7RATCHETUi(RATCHET *self, unsigned int pressed)
{
    if (pressed & 0x10) {
        return 1;
    }
    if ((pressed & 0x80) || (pGV->unk_42 != 0 && (pressed & 0x100))) {
        return 1;
    }
    return 0;
}
