/* CorrectEndianTrigger__FR7Trigger -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Byte-swaps a trigger: its first word, its two matrices and the word after them.
 * The local words are not cleared before their bytes are set one by one: the retail code
 * masks their old contents too.
 *
 * Adapted from rac-sac-decomp src/levels/shared/CorrectEndianFlyingCarSpawnerPvars__FR21FlyingCarSpawnerPvars.c.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Trigger {
    unsigned int unk_00;            /* 0x00 */
    MATRIX4 localToWorld;           /* 0x04 */
    MATRIX4 worldToLocal;           /* 0x44 */
    unsigned int unk_84;            /* 0x84 */
} Trigger;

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

extern void CorrectEndianMatrix__FR7MATRIX4(MATRIX4 *matrix);

void CorrectEndianTrigger__FR7Trigger(Trigger *trigger)
{
    Reverse32(&trigger->unk_00);
    CorrectEndianMatrix__FR7MATRIX4(&trigger->localToWorld);
    CorrectEndianMatrix__FR7MATRIX4(&trigger->worldToLocal);
    Reverse32(&trigger->unk_84);
}
