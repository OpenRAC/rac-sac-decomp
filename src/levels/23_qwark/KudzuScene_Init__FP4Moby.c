/* KudzuScene_Init__FP4Moby -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the scene's moby links and adds the scene to its enemy wave; fails when a
 * required link is missing.
 */

typedef struct Moby Moby;

typedef struct {
    Moby *moby;
} MobyLink;

typedef struct {
    MobyLink link_00;       /* 0x00 */
    MobyLink link_04;       /* 0x04 optional */
    MobyLink wave;          /* 0x08 */
    MobyLink link_0C;       /* 0x0C */
    MobyLink link_10;       /* 0x10 */
    MobyLink link_14;       /* 0x14 */
} KudzuSceneParams;

struct Moby {
    char pad_00[0x54];
    KudzuSceneParams *params;   /* 0x54 */
};

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void KudzuScene_Activate__FP4Moby(Moby *self);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*activate)(Moby *));

int KudzuScene_Init__FP4Moby(Moby *self)
{
    KudzuSceneParams *params = self->params;

    if (MOBY_InitMobyLink__FP8MobyLinkb(&params->link_00, 0)
        && MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0)
        && MOBY_InitMobyLink__FP8MobyLinkb(&params->link_0C, 0)
        && MOBY_InitMobyLink__FP8MobyLinkb(&params->link_10, 0)
        && MOBY_InitMobyLink__FP8MobyLinkb(&params->link_14, 0)) {
        MOBY_InitMobyLink__FP8MobyLinkb(&params->link_04, 0);
        EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave.moby, self, KudzuScene_Activate__FP4Moby);
        return 1;
    }
    return 0;
}
