/* GetBoneMtxArray__11ApeSkeleton -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Brings the skeleton up to date and returns its bone matrices, laid out for the shader in an array that
 * all skeletons share. The retail code also counts through the array once, the first time, because the
 * constructor of a matrix is empty.
 */

typedef struct AMtx {
    float m[4][4];
} AMtx;

typedef struct ApeSkeleton ApeSkeleton;
extern void Sync__11ApeSkeleton(ApeSkeleton *self);
extern void SyncShaderMtx__11ApeSkeletonP4AMtx(ApeSkeleton *self, AMtx *out);
extern int D_FE_0024C690;
extern AMtx D_FE_00248690[256];

AMtx *GetBoneMtxArray__11ApeSkeleton(ApeSkeleton *self)
{
    Sync__11ApeSkeleton(self);
    if (D_FE_0024C690 == 0) {
        int i;

        for (i = 255; i != -1; i--) {
        }
        D_FE_0024C690 = 1;
    }
    SyncShaderMtx__11ApeSkeletonP4AMtx(self, D_FE_00248690);
    return D_FE_00248690;
}
