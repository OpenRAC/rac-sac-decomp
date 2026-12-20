/* PostAnimCallback__13EnemyTakeDownP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the animation translator's post-animation step for the moby unless
 * the translator's flag byte at 0x74 is set.
 *
 * Adapted from rac-sac-decomp src/levels/01_museum/Timestep__23AlertMoveToValidFirePosf.c.
 */

struct TakeDownTrans {
    char pad_00[0x74];
    unsigned char flags74;      /* 0x74 */
};

struct TakeDownOwner {
    char pad_00[0xC];
    struct TakeDownTrans *trans; /* 0xC */
};

struct TakeDownState {
    char pad_00[0x4];
    struct TakeDownOwner *owner; /* 0x4 */
};

extern void AnimTranslator_PostAnim__FP14AnimTranslatorP4MobyP7MATRIX4(struct TakeDownTrans *trans, void *moby, void *matrix);

void PostAnimCallback__13EnemyTakeDownP4Moby(struct TakeDownState *self, void *moby)
{
    struct TakeDownOwner *owner = self->owner;

    if (owner->trans->flags74 == 0)
        AnimTranslator_PostAnim__FP14AnimTranslatorP4MobyP7MATRIX4(owner->trans, moby, 0);
}
