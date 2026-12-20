/* Update__27ApePointMassPointConstraint -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the constraint is enabled, calls the attached object's virtual
 * constraint handler with the constraint's float value and its sub-block.
 */

struct PointMassPointConstraint;
struct PMPCTarget;
struct PMPCVTable;

typedef void (*PMPCHandler)(void *self, float value, void *block);

struct PMPCVTable {
    char pad_00[0x38];
    short f_38;                     /* this adjustment */
    char pad_3A[2];
    PMPCHandler f_3C;
};

struct PMPCTarget {
    char pad_00[0x64];
    struct PMPCVTable *f_64;
};

struct PointMassPointConstraint {
    float f_00;
    unsigned char f_04;             /* enabled flag */
    char pad_05[0xB];
    char f_10[0x10];                /* sub-block passed to the handler */
    struct PMPCTarget *f_20;
};

void Update__27ApePointMassPointConstraint(struct PointMassPointConstraint *self)
{
    if (self->f_04) {
        struct PMPCTarget *target = self->f_20;
        struct PMPCVTable *vt = target->f_64;

        vt->f_3C((char *)target + vt->f_38, self->f_00, self->f_10);
    }
}
