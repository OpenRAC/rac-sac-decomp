/* FinalBossAnim_Blend__FP13FinalBossAnimP4MobyUi -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers the main animation of the final boss and blends to it.
 */

struct Moby;

typedef struct ANIM_Secondary {
    int field_00;                           /* 0x00 */
} ANIM_Secondary;

typedef struct FinalBossAnim {
    unsigned int bone;                      /* 0x00 */
    unsigned int anim;                      /* 0x04 */
    unsigned int secondaryAnim;             /* 0x08 */
    ANIM_Secondary secondary;               /* 0x0C */
} FinalBossAnim;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void FinalBossAnim_Blend__FP13FinalBossAnimP4MobyUi(FinalBossAnim *self, struct Moby *moby, unsigned int anim)
{
    self->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.15f, 0, 1, 0.0f);
}
