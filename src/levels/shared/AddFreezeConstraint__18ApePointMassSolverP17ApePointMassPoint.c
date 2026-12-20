/* AddFreezeConstraint__18ApePointMassSolverP17ApePointMassPoint -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates a point-freeze constraint for the given mass point, sets its base
 * constraint fields, switches it to the freeze-point vtable, and appends it to
 * the solver's constraint array. Returns the new constraint.
 */

typedef unsigned int AVec3 __attribute__((mode(TI), aligned(16)));

struct ApePointMass;

typedef struct ApePointMassPointConstraint {
    float weight;                       /* 0x00 */
    unsigned char enabled;              /* 0x04 */
    unsigned char pad_05[0x3];
    const void *vtable;                 /* 0x08 */
    unsigned char pad_0C[0x4];
    AVec3 frozen;                       /* 0x10 */
    struct ApePointMass *mass;          /* 0x20 */
    unsigned char pad_24[0xC];          /* 0x24 */
} ApePointMassPointConstraint;

struct ApeArray {
    void **items;
    unsigned short count;
    unsigned short capacity;
};

typedef struct ApePointMassSolver {
    unsigned char pad_00[0x4];          /* 0x00 */
    struct ApeArray constraints;        /* 0x04 */
} ApePointMassSolver;

extern char _vt$27ApePointMassPointConstraint[];
extern char _vt$33ApePointMassFreezePointConstraint[];
extern AVec3 _10AVec3Const$ZERO;
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern void Append__t9ApeTArray1ZP22ApePointMassConstraintRCP22ApePointMassConstraint(struct ApeArray *array, void **item);

ApePointMassPointConstraint *AddFreezeConstraint__18ApePointMassSolverP17ApePointMassPoint(ApePointMassSolver *self, struct ApePointMass *mass)
{
    ApePointMassPointConstraint *c;
    ApePointMassPointConstraint *item;

    c = _Alloc__6ApeMemUi10ApeMemPooli(0x30, 0, 0x10);
    c->vtable = _vt$27ApePointMassPointConstraint;
    c->enabled = 1;
    c->weight = 1.0f;
    c->frozen = _10AVec3Const$ZERO;
    c->mass = mass;
    c->vtable = _vt$33ApePointMassFreezePointConstraint;
    item = c;
    Append__t9ApeTArray1ZP22ApePointMassConstraintRCP22ApePointMassConstraint(&self->constraints, (void **)&item);
    return c;
}
