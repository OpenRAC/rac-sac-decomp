/* GetWorldToLineMatrix__FP7MATRIX4PC4VEC3T1 -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a look-at frame from a direction and an origin and writes the inverse of that
 * frame, the world-to-line transform, into the output matrix.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                /* 0x00 */
} MATRIX4;

extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(MATRIX4 *out, const MATRIX4 *in, int hint);

static __inline__ VEC3 *GetRow(MATRIX4 *matrix, int row)
{
    return (VEC3 *)&matrix->row[row];
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void GetWorldToLineMatrix__FP7MATRIX4PC4VEC3T1(MATRIX4 *out, const VEC3 *origin, const VEC3 *direction)
{
    MATRIX4 frame;

    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(GetRow(&frame, 0), GetRow(&frame, 1), direction);
    CopyVec3(GetRow(&frame, 2), direction);
    CopyVec3((VEC3 *)&frame.row[3], origin);
    VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(out, &frame, 0);
}
