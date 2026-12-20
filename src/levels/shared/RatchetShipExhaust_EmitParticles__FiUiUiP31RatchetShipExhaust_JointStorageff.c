/* RatchetShipExhaust_EmitParticles__FiUiUiP31RatchetShipExhaust_JointStorageff -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the attachment pointer of each joint record into the engine-part
 * slot for the given index, then emits one exhaust particle group per record.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/.
 */

struct RatchetShipExhaustJoint {
    char pad_00[8];
    char attachment[0x30];  /* 0x08 */
    char pad_38[0x10];      /* 0x38 */
};

extern char EngineParts[];

extern void RatchetShipExhaust_EmitParticles__FiUiUiffff(int a0, unsigned int a1, unsigned int a2, float f12, float f13, float f14, float f15);

void RatchetShipExhaust_EmitParticles__FiUiUiP31RatchetShipExhaust_JointStorageff(int a0, unsigned int a1, unsigned int a2, struct RatchetShipExhaustJoint *a3, float f12, float f13)
{
    char *base = EngineParts + (a1 << 7);
    unsigned int i;

    if (a3 == 0) {
        return;
    }
    if (a2 == 0) {
        return;
    }
    for (i = 0; i < a2; i++) {
        *(char **)(base + 0x68) = a3[i].attachment;
        RatchetShipExhaust_EmitParticles__FiUiUiffff(a0, a1, 1, 0.0f, 0.0f, f12, f13);
    }
}
