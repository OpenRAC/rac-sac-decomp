/* BoatTrail_Update__FP9BoatTrailPC4VEC3N21PC15BoatTrailConfigfb -- 256 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits the next joint of a boat's trail: places the configured offset in the
 * boat's frame, scrolls the texture offset and passes the point to the ribbon.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];                        /* 0x00: left, up, at, position */
} MATRIX43;

typedef struct RIBBON_LinearVOffsetPoint {
    VEC3 pos;                           /* 0x00 */
    VEC3 side;                          /* 0x0C */
    float width;                        /* 0x18 */
} RIBBON_LinearVOffsetPoint;

typedef struct BoatTrail {
    char pad_00[0x1C];
    float vOffset;                      /* 0x1C */
} BoatTrail;

typedef struct BoatTrailConfig {
    int unk_00;
    VEC3 offset;                        /* 0x04 */
} BoatTrailConfig;

extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void RIBBON_EmitJoint__FP25RIBBON_LinearVOffsetGroupPC25RIBBON_LinearVOffsetPointb(void *group, const RIBBON_LinearVOffsetPoint *point, int visible);

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

/* Builds a frame at pos that looks along look. */
static __inline__ void LookAt(MATRIX43 *m, const VEC3 *pos, const VEC3 *up, const VEC3 *look)
{
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(&m->row[0], &m->row[2], up, look);
    Copy(&m->row[1], up);
    Copy(&m->row[3], pos);
}

void BoatTrail_Update__FP9BoatTrailPC4VEC3N21PC15BoatTrailConfigfb(BoatTrail *self, const VEC3 *pos, const VEC3 *up, const VEC3 *look, const BoatTrailConfig *config, float width, int visible)
{
    RIBBON_LinearVOffsetPoint point;
    MATRIX43 frame;

    point.width = width;
    LookAt(&frame, pos, up, look);
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&point.pos, &frame, &config->offset);
    Copy(&point.side, &frame.row[0]);
    self->vOffset += -2.0f * (1.0f / 25.0f);
    if (self->vOffset < 0.0f) {
        self->vOffset += 1.0f;
    }
    RIBBON_EmitJoint__FP25RIBBON_LinearVOffsetGroupPC25RIBBON_LinearVOffsetPointb(self, &point, visible);
}
