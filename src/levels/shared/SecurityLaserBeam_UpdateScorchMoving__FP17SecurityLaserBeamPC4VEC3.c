/* SecurityLaserBeam_UpdateScorchMoving__FP17SecurityLaserBeamPC4VEC3 -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds the end of the beam to the scorch ribbon when the normal of a surface is given.
 * The ribbon is broken when the end jumped by more than one unit.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct RIBBON_LinearPoint {
    VEC3 pos;                   /* 0x00 */
    VEC3 normal;                /* 0x0C */
    float field_18;             /* 0x18 */
    int field_1C;               /* 0x1C */
} RIBBON_LinearPoint;

typedef struct RIBBON_LinearGroup {
    struct RIBBON_LinearGroup *next;    /* 0x00 */
    struct RIBBON_LinearGroup *prev;    /* 0x04 */
} RIBBON_LinearGroup;

typedef struct SecurityLaserBeam {
    char pad_00[0xCC];
    VEC3 end;                   /* 0xCC */
    char pad_D8[0x20];
    RIBBON_LinearGroup scorch;  /* 0xF8 */
} SecurityLaserBeam;

extern void RIBBON_GetCurrentPoint__FPC18RIBBON_LinearGroupP18RIBBON_LinearPoint(const RIBBON_LinearGroup *group, RIBBON_LinearPoint *point);
extern void RIBBON_EmitJoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointb(RIBBON_LinearGroup *group, const RIBBON_LinearPoint *point, int breakRibbon);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SetVector(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ int IsEmpty(const RIBBON_LinearGroup *group)
{
    return group->prev == group;
}

static __inline__ int HasJumped(const RIBBON_LinearGroup *group, const RIBBON_LinearPoint *point)
{
    RIBBON_LinearPoint last;

    if (IsEmpty(group)) {
        return 0;
    }
    RIBBON_GetCurrentPoint__FPC18RIBBON_LinearGroupP18RIBBON_LinearPoint(group, &last);
    return DistanceSquared(&last.pos, &point->pos) > 1.0f;
}

void SecurityLaserBeam_UpdateScorchMoving__FP17SecurityLaserBeamPC4VEC3(SecurityLaserBeam *self, const VEC3 *normal)
{
    if (normal != 0) {
        RIBBON_LinearPoint point;
        int jumped;

        point.field_18 = 0.5f;
        SetVector(&point.normal, normal->x, normal->y, normal->z);
        point.field_1C = 0;
        CopyVector(&point.pos, &self->end);
        jumped = HasJumped(&self->scorch, &point);
        RIBBON_EmitJoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointb(&self->scorch, &point, jumped);
    }
}
