/* RATCHET_CheckSwitchToHookshot__FP7RATCHET -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks whether Ratchet should switch to the hookshot by himself: its button
 * must be held, a hookshot target must be near, and the current weapon must not
 * already be the hookshot. Returns 1 when it switches.
 * The null test of the controls, which always passes, is in the retail code.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_04A620.c.
 */

struct RATCHET;

struct GlobalView {
    char pad_00[0x42];
    unsigned short field_42;                    /* 0x42 */
};

extern struct GlobalView *pGV;

struct Moby;
extern struct Moby *HOOKSHOT_FindNearPlayer__FP7RATCHETb(struct RATCHET *ratchet, int flag);
extern void WEAPON_AutoswitchToHypershot__FP6PLAYER(void *player);

typedef struct Controls {
    char pad_00[0x14];
    unsigned int held;          /* 0x14 */
    unsigned int pressed;       /* 0x18 */
    char pad_1C[0x8];
} Controls;

struct RATCHET {
    char pad_000[0x80];
    Controls controls;                          /* 0x080 */
    char pad_0A4[0x344 - 0xA4];
    int field_344;                              /* 0x344 */
    char pad_348[0xB08 - 0x348];
    int field_B08;                              /* 0xB08 */
};

int RATCHET_CheckSwitchToHookshot__FP7RATCHET(struct RATCHET *ratchet)
{
    Controls *controls;
    unsigned int held;

    if (ratchet->field_B08 == 0) {
        return 0;
    }
    controls = &ratchet->controls;
    if (controls == 0) {
        return 0;
    }
    held = controls->held;
    if ((held & 0x40) == 0 && (pGV->field_42 == 0 || (held & 0x200) == 0)) {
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
