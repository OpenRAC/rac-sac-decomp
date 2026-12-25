/* CorrectEndianGDEAnimationController__FR23GDE_AnimationController -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Byte-swaps an animation controller: two 32-bit fields and a data reference.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CorrectEndianFlyingCarSpawnerPvars__FR21FlyingCarSpawnerPvars.c.
 */

typedef struct GDE_AnimationController {
    unsigned int unk_00;            /* 0x00 */
    char pad_04[4];
    unsigned int unk_08;            /* 0x08 */
    void *data;                     /* 0x0C */
} GDE_AnimationController;

union Word32 {
    unsigned int value;
    struct {
        unsigned int b0 : 8;
        unsigned int b1 : 8;
        unsigned int b2 : 8;
        unsigned int b3 : 8;
    } bytes;
};

static __inline__ void Reverse32(void *field)
{
    union Word32 w;
    unsigned char *p = (unsigned char *)field;

    w.bytes.b3 = p[0];
    w.bytes.b2 = p[1];
    w.bytes.b1 = p[2];
    w.bytes.b0 = p[3];
    *(unsigned int *)field = w.value;
}

extern void ApeEndianSwap__H1Zv_RPX01_v(void **pointer);

void CorrectEndianGDEAnimationController__FR23GDE_AnimationController(GDE_AnimationController *controller)
{
    Reverse32(&controller->unk_00);
    Reverse32(&controller->unk_08);
    ApeEndianSwap__H1Zv_RPX01_v(&controller->data);
}
