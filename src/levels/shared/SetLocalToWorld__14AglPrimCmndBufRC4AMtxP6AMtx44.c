/* SetLocalToWorld__14AglPrimCmndBufRC4AMtxP6AMtx44 -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the given matrix into the command buffer's local-to-world matrix.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

struct AMtx {
    u128 row[4];                /* 0x00 */
};

struct AglPrimCmndBuf;
struct AMtx44;

extern struct AMtx D_FE_002269C0;

void SetLocalToWorld__14AglPrimCmndBufRC4AMtxP6AMtx44(struct AglPrimCmndBuf *self, const struct AMtx *localToWorld,
                                                      struct AMtx44 *localToScreen)
{
    u128 r0 = localToWorld->row[0];
    u128 r1 = localToWorld->row[1];
    u128 r2 = localToWorld->row[2];
    u128 r3 = localToWorld->row[3];
    D_FE_002269C0.row[0] = r0;
    D_FE_002269C0.row[1] = r1;
    D_FE_002269C0.row[2] = r2;
    D_FE_002269C0.row[3] = r3;
}
