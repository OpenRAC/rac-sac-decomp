/* func_L03_1350B8 -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds one controller per grind rail in the level: an orthonormal frame at the
 * start of the rail, raised by a fixed offset, plus the Moby that owns the rail.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct Rail {
    int unk_00;
    VEC3 *points; /* 0x04 */
} Rail;

typedef struct RailParams {
    char pad_00[0x10];
    Rail *rail; /* 0x10 */
} RailParams;

typedef struct Moby {
    char pad_00[0x54];
    RailParams *params; /* 0x54 */
    char pad_58[0x28];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys; /* 0x0C */
    char pad_10[0x2C];
    int count; /* 0x3C */
} MobyType;

typedef struct GrindRailController {
    MATRIX43 matrix; /* 0x00 */
    Moby *moby;      /* 0x30 */
} GrindRailController;

extern int g_grindrail_controllerCount;
extern GrindRailController *g_grindrail_controllers;
extern const VEC3 D_L03_002D8B68;

extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern int func_L03_134F90(VEC3 *out, Rail *rail, int segment, float t);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43fff(VEC3 *out, const MATRIX43 *m, float x, float y, float z);

static __inline__ void *Alloc(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 0x10) : 0;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void func_L03_1350B8(void)
{
    MobyType *type;
    GrindRailController *controllers;
    GrindRailController *controller;
    Moby *moby;
    Moby *end;

    g_grindrail_controllerCount = 0;
    type = MOBY_GetType__FUi(0x4D4E4415);
    if (type != 0) {
        controllers = Alloc(type->count * sizeof(GrindRailController));
        controller = controllers;
        moby = type->mobys;
        end = moby + type->count;
        for (; moby != end; moby++) {
            Rail *rail = moby->params->rail;
            VEC3 forward;

            if (rail != 0 && func_L03_134F90(&forward, rail, 0, 1.0f / 64.0f)) {
                VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&controller->matrix.row[0], &controller->matrix.row[1], &forward);
                CopyVec3(&controller->matrix.row[2], &forward);
                controller->matrix.row[3] = rail->points[0];
                VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43fff(&controller->matrix.row[3], &controller->matrix, 0.0f,
                                                       D_L03_002D8B68.y, D_L03_002D8B68.z);
                controller->moby = moby;
                controller++;
            }
        }
        g_grindrail_controllers = controllers;
        g_grindrail_controllerCount = controller - controllers;
    }
}
