/* SnowTrail_Update__FP9SnowTrailPC4VEC3N21PC15SnowTrailConfigfb -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one joint of a snow trail: places the configured offset in the board's
 * frame and orients the ribbon along the frame's left axis.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct MATRIX43 {
    VEC3 left;                      /* 0x00 */
    VEC3 up;                        /* 0x0C */
    VEC3 at;                        /* 0x18 */
    VEC3 pos;                       /* 0x24 */
} MATRIX43;

typedef struct SnowTrailConfig {
    int unk_00;
    VEC3 offset;                    /* 0x04 */
} SnowTrailConfig;

typedef struct RIBBON_LinearPoint {
    VEC3 pos;                       /* 0x00 */
    VEC3 side;                      /* 0x0C */
    float alpha;                    /* 0x18 */
    float unk_1C;
} RIBBON_LinearPoint;

extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void RIBBON_EmitJoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointb(void *group, const RIBBON_LinearPoint *point, int restart);

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void BuildFrame(MATRIX43 *m, const VEC3 *pos, const VEC3 *up, const VEC3 *look)
{
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(&m->left, &m->at, up, look);
    CopyVec(&m->up, up);
    CopyVec(&m->pos, pos);
}

void SnowTrail_Update__FP9SnowTrailPC4VEC3N21PC15SnowTrailConfigfb(void *self, const VEC3 *pos, const VEC3 *up, const VEC3 *look, const SnowTrailConfig *config, float alpha, int restart)
{
    RIBBON_LinearPoint point;
    MATRIX43 frame;

    point.alpha = alpha;
    point.unk_1C = 0.0f;
    BuildFrame(&frame, pos, up, look);
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&point.pos, &frame, &config->offset);
    CopyVec(&point.side, &frame.left);
    RIBBON_EmitJoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointb(self, &point, restart);
}
