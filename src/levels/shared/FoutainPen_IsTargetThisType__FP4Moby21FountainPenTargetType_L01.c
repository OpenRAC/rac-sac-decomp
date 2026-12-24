/* FoutainPen_IsTargetThisType__FP4Moby21FountainPenTargetType -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether an object is a fountain pen target of the given type.
 */

struct MobyType;

typedef struct Moby {
    char pad_00[0x40];
    struct MobyType *type;              /* 0x40 */
} Moby;

extern struct MobyType *D_L01_003B1D48[];       /* object type of each target type */

int FoutainPen_IsTargetThisType__FP4Moby21FountainPenTargetType(Moby *moby, int targetType)
{
    return moby->type == D_L01_003B1D48[targetType];
}
