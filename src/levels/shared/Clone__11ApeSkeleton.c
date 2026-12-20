/* Clone__11ApeSkeleton -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a new skeleton from this skeleton's definition and copies this
 * skeleton into it.
 *
 * Adapted from rac-sac-decomp src/levels/shared/Clone__15AglMaterialBase.c.
 */

typedef struct ApeSkeleton {
    char pad_00[0x20];
    void *def_20;  /* 0x20 */
} ApeSkeleton;

extern ApeSkeleton *Create__11ApeSkeletonRC14ApeSkeletonDef(void *def);
extern void Copy__11ApeSkeletonRC11ApeSkeleton(ApeSkeleton *self,
                                               const ApeSkeleton *other);

ApeSkeleton *Clone__11ApeSkeleton(ApeSkeleton *self)
{
    ApeSkeleton *skeleton = Create__11ApeSkeletonRC14ApeSkeletonDef(self->def_20);

    Copy__11ApeSkeletonRC11ApeSkeleton(skeleton, self);
    return skeleton;
}
