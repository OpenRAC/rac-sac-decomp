/* SetSkeleton__11ApeInstanceP11ApeSkeleton -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the instance another skeleton and releases the one it had.
 */

typedef struct ApeSkeleton ApeSkeleton;

typedef struct ApeInstance {
    unsigned char pad_00[0x11C];
    ApeSkeleton *skeleton;                  /* 0x11C */
} ApeInstance;

extern void Release__11ApeSkeleton(ApeSkeleton *self);

void SetSkeleton__11ApeInstanceP11ApeSkeleton(ApeInstance *self, ApeSkeleton *skeleton)
{
    if (self->skeleton != skeleton) {
        if (self->skeleton != 0) {
            Release__11ApeSkeleton(self->skeleton);
        }
        self->skeleton = skeleton;
    }
}
