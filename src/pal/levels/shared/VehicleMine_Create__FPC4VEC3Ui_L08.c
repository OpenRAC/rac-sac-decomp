/* VehicleMine_Create__FPC4VEC3Ui -- 504 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Drops a mine at a position: it settles on the ground below, or goes off at
 * once when it lands on something that sets it off.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct CollSurfaceInfo {
    VEC3 normal; /* 0x00 */
    char pad_0C[0x14];
} CollSurfaceInfo;

typedef struct MineObject {
    char pad_00[0x10];
    int unk_10; /* 0x10 */
} MineObject;

typedef struct MineState {
    int unk_00; /* 0x00 */
} MineState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[5];
    unsigned char mode; /* 0x45 */
    char pad_46[2];
    MineObject *object; /* 0x48 */
    char pad_4C[0xC];
    MineState *state; /* 0x58 */
    char pad_5C[0x14];
    float field_70; /* 0x70 */
} Moby;

typedef struct MineTuning {
    float probeDepth;
} MineTuning;

extern const VEC3 G_UpVector;
extern int G_levelId;
extern MATRIX3 g_identityMatrix3;
extern MineTuning D_L08_0024E844;

extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, unsigned char n);
extern void VehicleSection_RegisterDynamicMoby__FP4Moby(Moby *moby);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *hit, CollSurfaceInfo *info, const VEC3 *from, float length, int mask, int flags);
extern int VehicleMine_ShouldExplode__FP4MobyP15CollSurfaceInfo(Moby *self, CollSurfaceInfo *info);
extern void VehicleMine_DealDamage__FP4Moby(Moby *self);
extern void VehicleMine_Explode__FP4Moby(Moby *self);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *at, const VEC3 *up);
extern void VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(MATRIX4 *dst, const MATRIX3 *src);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);

#define TYPE_VEHICLE_MINE 0x33948147

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Copy(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void Orient(Moby *self, const VEC3 *normal)
{
    if (G_levelId == 8) {
        VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3((VEC3 *)&self->matrix.row[0], (VEC3 *)&self->matrix.row[2], normal);
        Copy((VEC3 *)&self->matrix.row[1], normal);
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, 0.4f, 0.4f, 0.4f);
    } else {
        VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(&self->matrix, &g_identityMatrix3);
    }
}

void VehicleMine_Create__FPC4VEC3Ui(const VEC3 *pos, unsigned int id)
{
    Moby *self = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(TYPE_VEHICLE_MINE, id, 0, 0);

    if (self != 0) {
        CollSurfaceInfo info;
        VEC3 from;
        float hit;
        float lift = 1.0f;
        unsigned char onGround;

        VehicleSection_RegisterDynamicMoby__FP4Moby(self);
        Set(&from, pos->x, pos->y + lift, pos->z);
        Copy(&info.normal, &G_UpVector);
        Copy((VEC3 *)&self->matrix.row[3], pos);

        onGround = MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&hit, &info, &from, from.y - D_L08_0024E844.probeDepth, 0x38, 0);
        if (!onGround || hit > 1.5f) {
            self->mode = 0;
            if (G_levelId == 8) {
                self->object->unk_10 = 0;
            }
            self->state->unk_00 = 0;
        } else {
            self->matrix.row[3].y += lift - hit;
            self->mode = 1;
            if (VehicleMine_ShouldExplode__FP4MobyP15CollSurfaceInfo(self, &info)) {
                VehicleMine_DealDamage__FP4Moby(self);
                VehicleMine_Explode__FP4Moby(self);
                return;
            }
        }

        Orient(self, &info.normal);
        self->field_70 = 25.0f;
    }
}
