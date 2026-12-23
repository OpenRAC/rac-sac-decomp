/* __27ApePointMassPointConstraint -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs an enabled point constraint of full weight that holds no point yet.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct { u128 q; } AVec3;

typedef struct ApePointMassPointConstraint {
    float weight;               /* 0x00 */
    unsigned char enabled;      /* 0x04 */
    const void *vtable;         /* 0x08 */
    AVec3 offset;               /* 0x10 */
    void *point;                /* 0x20 */
} ApePointMassPointConstraint;

extern char _vt$27ApePointMassPointConstraint[];
extern AVec3 _10AVec3Const$ZERO;

ApePointMassPointConstraint *__27ApePointMassPointConstraint(ApePointMassPointConstraint *self)
{
    self->weight = 1.0f;
    self->vtable = _vt$27ApePointMassPointConstraint;
    self->enabled = 1;
    self->offset = _10AVec3Const$ZERO;
    self->point = 0;
    return self;
}
