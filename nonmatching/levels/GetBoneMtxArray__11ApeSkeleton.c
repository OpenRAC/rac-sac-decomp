/* GetBoneMtxArray__11ApeSkeleton -- 128 bytes. FE.REL 0x0BDDB0 (31 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement, but only through a
 * construct the rules do not accept.
 * The attempt compiles to the exact retail bytes in every placement, so
 * there is no difference. It only does so through a counting loop with no
 * body: a local counter is set to a fixed starting value and decremented
 * until it reaches minus one. The loop exists only to emit the padding
 * instructions the retail has at that point.
 *
 * Syncs the skeleton, performs a one-time preparation guarded by a flag,
 * then syncs the shared shader matrix array to the skeleton and returns
 * that array.
 *
 * Reopen when evidence shows what real statement produced those padding
 * instructions in the original (a sibling that has the same padding next to
 * a stripped debug or assertion macro would show it), so a legitimate
 * source form can replace the loop.
 */
extern int D_FE_0024C690;
extern unsigned char D_FE_00248690[];
extern void Sync__11ApeSkeleton(void *self);
extern void SyncShaderMtx__11ApeSkeletonP4AMtx(void *self, void *mtx);

void *GetBoneMtxArray__11ApeSkeleton(void *self)
{
    int i;

    Sync__11ApeSkeleton(self);
    if (D_FE_0024C690 == 0) {
        i = 0xFF;
        while (i != -1) {
            i--;
        }
        D_FE_0024C690 = 1;
    }
    SyncShaderMtx__11ApeSkeletonP4AMtx(self, D_FE_00248690);
    return D_FE_00248690;
}
