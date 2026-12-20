/* CalcBBox__11ApeSkeletonR8ApeAABox -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Syncs the skeleton, then resets the box to the first bone's position and
 * expands it over the remaining bones.
 */

typedef struct ApeSkeleton {
    char pad_00[0x2C];
    unsigned short boneCount;  /* 0x2C */
    char pad_2E[0x38 - 0x2E];
    char *bones;               /* 0x38: array of 64-byte bone records */
} ApeSkeleton;

extern void Sync__11ApeSkeleton(ApeSkeleton *self);
extern void Reset__8ApeAABoxRC5AVec3(void *box, const void *pos);
extern void ExpandTo__8ApeAABoxRC5AVec3(void *box, const void *pos);

void CalcBBox__11ApeSkeletonR8ApeAABox(ApeSkeleton *self, void *box)
{
    unsigned int i;

    Sync__11ApeSkeleton(self);
    i = 1;
    Reset__8ApeAABoxRC5AVec3(box, self->bones + 0x30);
    while (i < self->boneCount) {
        ExpandTo__8ApeAABoxRC5AVec3(box, self->bones + ((i++) << 6) + 0x30);
    }
}
