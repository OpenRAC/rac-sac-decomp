/* RATCHET_ExitState__FP7RATCHET -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Cleans up the state that the hero leaves.
 */

struct Moby;

typedef struct RATCHET {
    char pad0[0xB0];
    int unkB0;
    char padB4[0x290];
    int weaponMode;
    char pad348[0x6C];
    struct Moby *weapon;
    char pad3B8[0x6FC];
    short state;
    char padAB6[0x16];
    float gravity;
} RATCHET;

extern unsigned char g_bRenderPlayerShadow;
extern int FIRSTPERSON_IsActive__FP6PLAYER(RATCHET *ratchet);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(RATCHET *ratchet, int force);
extern void MAGNABOOTS_ExitState__FP7RATCHET(RATCHET *ratchet);
extern void BOLTCRANK_ExitState__FP7RATCHET(RATCHET *ratchet);
extern void HOOKSHOT_ExitState__FP7RATCHET(RATCHET *ratchet);
extern void GRINDRAIL_ExitState__FP7RATCHET(RATCHET *ratchet);
extern void MOBY_SnapMobyAnim__FP4MobyUif(struct Moby *moby, unsigned int anim, float time);

void RATCHET_ExitState__FP7RATCHET(RATCHET *ratchet)
{
    switch (ratchet->state) {
    case 31:
        if (FIRSTPERSON_IsActive__FP6PLAYER(ratchet))
            FIRSTPERSON_ExitState__FP6PLAYERb(ratchet, 0);
        break;
    case 29:
        MAGNABOOTS_ExitState__FP7RATCHET(ratchet);
        break;
    case 20:
        BOLTCRANK_ExitState__FP7RATCHET(ratchet);
        break;
    case 33:
        HOOKSHOT_ExitState__FP7RATCHET(ratchet);
        break;
    case 56:
        ratchet->unkB0 = 0;
        ratchet->gravity = -0.012f;
        break;
    case 48:
        GRINDRAIL_ExitState__FP7RATCHET(ratchet);
        break;
    case 9:
    case 10:
    case 11:
        if (ratchet->weapon != 0 && ratchet->weaponMode == 1)
            MOBY_SnapMobyAnim__FP4MobyUif(ratchet->weapon, 0, 0.0f);
        break;
    case 25:
        g_bRenderPlayerShadow = 1;
        break;
    }
}
