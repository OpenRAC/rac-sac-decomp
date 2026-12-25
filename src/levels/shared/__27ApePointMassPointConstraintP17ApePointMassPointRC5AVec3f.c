/* __27ApePointMassPointConstraintP17ApePointMassPointRC5AVec3f -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds an enabled constraint from a point mass, a position and a weight.
 * The weight is first set to 1, a store that the given weight then overwrites.
 */

typedef unsigned int AVec3 __attribute__((mode(TI), aligned(16)));

typedef struct ApePointMassPoint ApePointMassPoint;

typedef struct ApePointMassPointConstraint {
    float weight;               /* 0x00 */
    unsigned char enabled;      /* 0x04 */
    char pad_05[3];
    const void *vtable;         /* 0x08 */
    char pad_0C[4];
    AVec3 position;             /* 0x10 */
    ApePointMassPoint *point;   /* 0x20 */
    char pad_24[0xC];
} ApePointMassPointConstraint;

extern char _vt$27ApePointMassPointConstraint[];

ApePointMassPointConstraint *__27ApePointMassPointConstraintP17ApePointMassPointRC5AVec3f(
    ApePointMassPointConstraint *self, ApePointMassPoint *point, const AVec3 *position, float weight)
{
    self->weight = 1.0f;
    self->enabled = 1;
    self->vtable = _vt$27ApePointMassPointConstraint;
    self->position = *position;
    self->point = point;
    self->weight = weight;
    return self;
}
