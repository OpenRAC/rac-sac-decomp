/* LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC8MATRIX43PPC4VEC3 -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits every piece of a shrapnel group from a scaled frame: takes the scale out of the
 * frame, computes each piece's trajectory and stores the pieces' positions when asked.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_03BD38.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];                    /* 0x00 */
} MATRIX43;

typedef struct LWSHRAPNEL_Form {
    char pad_00[0x28];
    VEC3 offset;                    /* 0x28 */
} LWSHRAPNEL_Form;

typedef struct LWSHRAPNEL_Group {
    char pad_00[0x20];
    const LWSHRAPNEL_Form *forms;   /* 0x20 */
    char pad_24[4];
    int count;                      /* 0x28 */
} LWSHRAPNEL_Group;

typedef struct LWSHRAPNEL_Trajectory {
    float field_00[4];              /* 0x00 */
} LWSHRAPNEL_Trajectory;

extern float sqrtf(float x);
extern int rand(void);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *in,
    float x, float y, float z);
extern void LWSHRAPNEL_ComputeTrajectory__FP21LWSHRAPNEL_TrajectoryPC17LWSHRAPNEL_TroupePC4VEC3PC8MATRIX43ff(
    LWSHRAPNEL_Trajectory *trajectory, const LWSHRAPNEL_Group *group, const VEC3 *offset, const MATRIX43 *frame,
    float scale, float seed);
extern const VEC3 *LWSHRAPNEL_Emit__FP17LWSHRAPNEL_TroupeiPC8MATRIX43fPC21LWSHRAPNEL_Trajectory(
    LWSHRAPNEL_Group *group, int index, const MATRIX43 *frame, float scale, const LWSHRAPNEL_Trajectory *trajectory);

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ const VEC3 *EmitPiece(LWSHRAPNEL_Group *group, int index, const MATRIX43 *frame,
    LWSHRAPNEL_Trajectory *trajectory, float scale)
{
    float seed = (float)rand();

    LWSHRAPNEL_ComputeTrajectory__FP21LWSHRAPNEL_TrajectoryPC17LWSHRAPNEL_TroupePC4VEC3PC8MATRIX43ff(trajectory,
        group, &group->forms[index].offset, frame, scale, seed);
    return LWSHRAPNEL_Emit__FP17LWSHRAPNEL_TroupeiPC8MATRIX43fPC21LWSHRAPNEL_Trajectory(group, index, frame, scale,
        trajectory);
}

void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC8MATRIX43PPC4VEC3(LWSHRAPNEL_Group *group, const MATRIX43 *frame,
    const VEC3 **positions)
{
    MATRIX43 unscaled;
    LWSHRAPNEL_Trajectory trajectory;
    float scale;
    float inverse;
    int i;

    scale = Length(&frame->row[2]);
    inverse = 1.0f / scale;
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(&unscaled, 0, frame, inverse, inverse, inverse);
    for (i = 0; i < group->count; i++) {
        const VEC3 *position = EmitPiece(group, i, &unscaled, &trajectory, scale);

        if (positions != 0)
            positions[i] = position;
    }
}
