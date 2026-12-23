/* MayBeKitten_Reset__Fv -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts every live kitten back in its first mode and pose, and restarts the
 * count of the ones left to hit.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;   /* 0x45 */
    char pad_46[0x1E];
    unsigned int flags;   /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;          /* 0x0C */
    char pad_10[0x2C];
    unsigned int count;   /* 0x3C */
} MobyType;

extern unsigned char D_L31_00389D90;
extern int D_L31_00389D8C;

extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);

void MayBeKitten_Reset__Fv(void)
{
    MobyType *type = MOBY_GetType__FUi(0xA795E820);
    unsigned int i;

    for (i = 0; i < type->count; i++) {
        Moby *moby = &type->mobys[i];

        if (moby->flags & 1) {
            moby->mode = 0;
            MOBY_SnapMobyAnim__FP4MobyUif(moby, 0, 0.0f);
        }
    }
    D_L31_00389D8C = type->count;
    D_L31_00389D90 = 0;
}
