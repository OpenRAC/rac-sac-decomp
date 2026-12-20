/* AddPointConstraint__18ApePointMassSolverP17ApePointMassPointRC5AVec3 -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates a point-mass point constraint, fills it from the point and the
 * offset vector, appends it to the solver's constraint array and returns it.
 */

typedef unsigned int AVec3 __attribute__((mode(TI), aligned(16)));

typedef struct ApePointMassPoint ApePointMassPoint;
typedef struct ApePointMassSolver ApePointMassSolver;
typedef struct ApePointMassPointConstraint {
    float weight_00;             /* 0x00 */
    unsigned char flag_04;       /* 0x04 */
    char pad_05[3];
    void *vt_08;                 /* 0x08 */
    char pad_0C[4];
    AVec3 offset_10;             /* 0x10 */
    ApePointMassPoint *point_20; /* 0x20 */
    char pad_24[0xC];
} ApePointMassPointConstraint;

extern char _vt$27ApePointMassPointConstraint[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, void *pool, int align);
extern void Append__t9ApeTArray1ZP22ApePointMassConstraintRCP22ApePointMassConstraint(void *array, ApePointMassPointConstraint **item);

ApePointMassPointConstraint *AddPointConstraint__18ApePointMassSolverP17ApePointMassPointRC5AVec3(ApePointMassSolver *self, ApePointMassPoint *point, const AVec3 *offset)
{
    ApePointMassPointConstraint *c;
    ApePointMassPointConstraint *item;

    c = _Alloc__6ApeMemUi10ApeMemPooli(0x30, 0, 0x10);
    c->weight_00 = 1.0f;
    c->vt_08 = _vt$27ApePointMassPointConstraint;
    c->flag_04 = 1;
    c->offset_10 = *offset;
    c->point_20 = point;
    item = c;
    Append__t9ApeTArray1ZP22ApePointMassConstraintRCP22ApePointMassConstraint((char *)self + 4, &item);
    return c;
}
