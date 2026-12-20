/* RATCHET_CheckSwitchToHookshot__FP7RATCHET -- 148 bytes. LEVEL3.REL 0x114BC0 (5 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: always-true test on an address (null test on
 * &ratchet->member):: sub = (char *)ratchet + 0x80; if (sub == 0) return 0;
 * then *(unsigned int *)(sub + 0x14). Without it: Without the test: first
 * difference at body byte 0x14, 30 words differ, 140 bytes against 148
 * (0/5).
 *
 * Checks whether Ratchet should auto-switch to the hookshot: the target sub
 * block must carry the grab flags, a hookshot target must be near, and the
 * current weapon must not already be the hookshot. Returns 1 when it
 * switches.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_04A620.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
struct RATCHET;
struct GlobalView {
    char pad_00[0x42];
    unsigned short field_42;                    /* 0x42 */
};

extern struct GlobalView *pGV;

extern int HOOKSHOT_FindNearPlayer__FP7RATCHETb(struct RATCHET *ratchet, int flag);
extern void WEAPON_AutoswitchToHypershot__FP6PLAYER(void *player);

struct RATCHET {
    char pad_000[0x344];
    int field_344;                              /* 0x344 */
    char pad_348[0xB08 - 0x348];
    int field_B08;                              /* 0xB08 */
};

int RATCHET_CheckSwitchToHookshot__FP7RATCHET(struct RATCHET *ratchet)
{
    char *sub;
    unsigned int flags;

    if (ratchet->field_B08 == 0) {
        return 0;
    }
    sub = (char *)ratchet + 0x80;
    if (sub == 0) {
        return 0;
    }
    flags = *(unsigned int *)(sub + 0x14);
    if ((flags & 0x40) == 0 && (pGV->field_42 == 0 || (flags & 0x200) == 0)) {
        return 0;
    }
    if (ratchet->field_344 == 0x16) {
        return 0;
    }
    if (HOOKSHOT_FindNearPlayer__FP7RATCHETb(ratchet, 0) == 0) {
        return 0;
    }
    WEAPON_AutoswitchToHypershot__FP6PLAYER(ratchet);
    return 1;
}
