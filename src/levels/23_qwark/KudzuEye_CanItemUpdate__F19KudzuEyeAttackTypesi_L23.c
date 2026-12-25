/* KudzuEye_CanItemUpdate__F19KudzuEyeAttackTypesi -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether an item of the given attack may update: the eye must exist and
 * be in neither mode 0 nor mode 6, use that attack now and, when a stage of 0 or
 * more is given, be in that stage.
 */

typedef struct KudzuEyeState {
    char pad_000[0x1A8];
    unsigned char stage; /* 0x1A8 */
} KudzuEyeState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    KudzuEyeState *state; /* 0x58 */
} Moby;

extern Moby *D_L23_0020C574;
extern int KudzuEye_GetCurrentAttacks__FP4Moby(Moby *moby);

int KudzuEye_CanItemUpdate__F19KudzuEyeAttackTypesi(int attack, int stage)
{
    Moby *eye = D_L23_0020C574;
    KudzuEyeState *state;

    if (eye == 0 || eye->mode == 0 || eye->mode == 6) {
        return 0;
    }
    state = eye->state;
    if (stage >= 0 && stage != state->stage) {
        return 0;
    }
    return (KudzuEye_GetCurrentAttacks__FP4Moby(D_L23_0020C574) & attack) != 0;
}
