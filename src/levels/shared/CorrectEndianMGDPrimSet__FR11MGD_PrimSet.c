/* CorrectEndianMGDPrimSet__FR11MGD_PrimSet -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Byte-swaps every sphere, box and upright capsule of a primitive set.
 */

typedef struct MGD_PrimSphere {
    char pad_00[0x10];
} MGD_PrimSphere;

typedef struct MGD_PrimAABB {
    char pad_00[0x18];
} MGD_PrimAABB;

typedef struct MGD_PrimUpCapsule {
    char pad_00[0x14];
} MGD_PrimUpCapsule;

typedef struct MGD_PrimSet {
    MGD_PrimSphere *spheres;        /* 0x00 */
    MGD_PrimAABB *boxes;            /* 0x04 */
    MGD_PrimUpCapsule *capsules;    /* 0x08 */
    unsigned char sphereCount;      /* 0x0C */
    unsigned char boxCount;         /* 0x0D */
    unsigned char capsuleCount;     /* 0x0E */
} MGD_PrimSet;

extern void CorrectEndianMGDPrimSphere__FR14MGD_PrimSphere(MGD_PrimSphere *sphere);
extern void CorrectEndianMGDPrimAABB__FR12MGD_PrimAABB(MGD_PrimAABB *box);
extern void CorrectEndianMGDPrimUpCapsule__FR17MGD_PrimUpCapsule(MGD_PrimUpCapsule *capsule);

void CorrectEndianMGDPrimSet__FR11MGD_PrimSet(MGD_PrimSet *set)
{
    unsigned int i;

    for (i = 0; i < set->sphereCount; i++)
        CorrectEndianMGDPrimSphere__FR14MGD_PrimSphere(&set->spheres[i]);
    for (i = 0; i < set->boxCount; i++)
        CorrectEndianMGDPrimAABB__FR12MGD_PrimAABB(&set->boxes[i]);
    for (i = 0; i < set->capsuleCount; i++)
        CorrectEndianMGDPrimUpCapsule__FR17MGD_PrimUpCapsule(&set->capsules[i]);
}
