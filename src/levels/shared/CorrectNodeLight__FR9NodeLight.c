/* CorrectNodeLight__FR9NodeLight -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Byte-swaps the second 32-bit field of a node light.
 * The local word is not cleared before its bytes are set one by one: the retail code
 * masks its old contents too.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CorrectEndianFlyingCarSpawnerPvars__FR21FlyingCarSpawnerPvars.c.
 */

typedef struct NodeLight {
    char pad_00[4];
    unsigned int unk_04;            /* 0x04 */
} NodeLight;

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

void CorrectNodeLight__FR9NodeLight(NodeLight *light)
{
    Reverse32(&light->unk_04);
}
