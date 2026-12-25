/* CorrectEndianMGDPartSet__FR11MGD_PartSet -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Byte-swaps a part set: the part count, the part reference and a vector.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CorrectEndianFlyingCarSpawnerPvars__FR21FlyingCarSpawnerPvars.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MGD_PartSet {
    struct MGD_Part *parts;         /* 0x00 */
    unsigned int count;             /* 0x04 */
    VEC3 unk_08;                    /* 0x08 */
} MGD_PartSet;

union Word32 {
    unsigned int value;
    struct {
        unsigned int b0 : 8;
        unsigned int b1 : 8;
        unsigned int b2 : 8;
        unsigned int b3 : 8;
    } bytes;
};

static __inline__ void Reverse32(unsigned int *field)
{
    const unsigned char *p = (const unsigned char *)field;
    unsigned int first = p[0];
    unsigned int second = p[1];
    unsigned int third = p[2];
    unsigned int fourth = p[3];
    union Word32 w;

    w.bytes.b3 = first;
    w.bytes.b2 = second;
    w.bytes.b1 = third;
    w.bytes.b0 = fourth;
    *field = w.value;
}

extern void ApeEndianSwap__H1Z8MGD_Part_RPX01_v(struct MGD_Part **pointer);
extern void CorrectEndianVec3__FR4VEC3(VEC3 *v);

void CorrectEndianMGDPartSet__FR11MGD_PartSet(MGD_PartSet *set)
{
    Reverse32(&set->count);
    ApeEndianSwap__H1Z8MGD_Part_RPX01_v(&set->parts);
    CorrectEndianVec3__FR4VEC3(&set->unk_08);
}
