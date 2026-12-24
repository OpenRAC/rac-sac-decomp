/* PowerupHealthVehicle_UpdateSphereEffect__FP4Moby -- 1296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the glows around a vehicle health pickup: the bobbing core, its halo,
 * the two pulsing shells and the five trails that orbit it. The camera-updated
 * flag is tested twice when the camera matrix is chosen; the retail code reads
 * and tests it twice as well.
 */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    float m[4][4];
} MATRIX4;

typedef struct {
    int unk_00;         /* 0x00 */
    char pad_04[4];
    unsigned int color; /* 0x08 */
    VEC4 pos;           /* 0x0C */
    char pad_1C[8];
    VEC3 offset;        /* 0x24 */
    char pad_30[0x14];
    VEC3 axis;          /* 0x44 */
} Particle;

typedef struct {
    Particle *trails[5];  /* 0x00 */
    char pad_14[0xC];
    Particle *innerShell; /* 0x20 */
    Particle *outerShell; /* 0x24 */
    Particle *core;       /* 0x28 */
    Particle *halo;       /* 0x2C */
    char pad_30[0x14];
    float angle;          /* 0x44 */
} PowerupHealthParams;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                    /* 0x30 */
    char pad_3C[0x18];
    PowerupHealthParams *params; /* 0x54 */
} Moby;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern const VEC4 G_ZeroVector;
extern VEC4 g_PUHV_ofs;
extern VEC3 g_PUHV_trail_axis[5];
extern VEC4 g_PUHV_trail_ofs[5];
extern float fmodf(float x, float y);
extern float sinf(float x);
extern float fabsf(float x);
extern unsigned int fptoui(float x);
extern Particle *MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(
    int system, float size, float grow, unsigned int color, Moby *moby, const VEC4 *offset, int joint,
    unsigned int texture, float spin, int blend, int flag);
extern void MobyOffsetGlow_Update__FP8Particle(Particle *particle);
extern void *SimpleFlame_Spawn__FUiPC4VEC4T1ffUiUifffP7MATRIX414DRAW_BlendModeUi(
    unsigned int system, const VEC4 *pos, const VEC4 *velocity, float drag, float size, unsigned int color,
    unsigned int colorEnd, float life, float spin, float sizeEnd, MATRIX4 *mtx, int blend, unsigned int flags);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, VEC3 *axis, float angle);

static __inline__ const MATRIX4 *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831855f);
    if (angle < 0.0f) {
        angle += 6.2831855f;
    }
    return angle;
}

void PowerupHealthVehicle_UpdateSphereEffect__FP4Moby(Moby *self)
{
    PowerupHealthParams *params = self->params;
    const MATRIX4 *camera;
    float wave;
    int isNear;
    unsigned int i;

    if (CameraMatrix() != 0) {
        camera = CameraMatrix();
    } else {
        camera = &g_identityMatrix;
    }

    params->angle = WrapAngle(params->angle + 0.017f);
    wave = sinf(params->angle);
    g_PUHV_ofs.y = wave * 0.05f + 0.5f;

    if (params->core == 0) {
        params->core = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(
            1, 0.4f, 0.0f, 0xFFFF4040, self, &g_PUHV_ofs, -1, 0xA5, 0.0f, 1, 1);
        if (params->core != 0) {
            params->core->unk_00 = 0;
        }
    } else {
        MobyOffsetGlow_Update__FP8Particle(params->core);
    }

    if (params->halo == 0) {
        params->halo = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(
            0, 0.4f, 0.02f, 0x60FF4040, self, &g_PUHV_ofs, -1, 0x54, 0.0f, 3, 1);
        if (params->halo != 0) {
            params->halo->unk_00 = 0;
        }
    } else {
        MobyOffsetGlow_Update__FP8Particle(params->halo);
    }

    if (params->innerShell == 0) {
        params->innerShell = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(
            1, 0.45f, -0.05f, 0xFF8080, self, &g_PUHV_ofs, -1, 0xA6, 0.0f, 1, 1);
        if (params->innerShell != 0) {
            params->innerShell->unk_00 = 0;
        }
    }
    if (params->innerShell != 0) {
        Particle *shell = params->innerShell;

        shell->color = (fptoui(wave * 110.0f + 145.0f) << 24) | 0xFF8080;
        MobyOffsetGlow_Update__FP8Particle(params->innerShell);
    }

    if (params->outerShell == 0) {
        params->outerShell = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(
            0, 0.45f, 0.05f, 0xFF8080, self, &g_PUHV_ofs, -1, 0xA6, 0.0f, 3, 1);
        if (params->outerShell != 0) {
            params->outerShell->unk_00 = 0;
        }
    }
    if (params->outerShell != 0) {
        Particle *shell = params->outerShell;

        shell->color = (fptoui(wave * 110.0f + 145.0f) << 24) | 0xFF8080;
        MobyOffsetGlow_Update__FP8Particle(params->outerShell);
    }

    isNear = 0;
    if (fabsf(camera->m[3][0] - self->pos.x) < 12.0f && fabsf(camera->m[3][1] - self->pos.y) < 12.0f &&
        fabsf(camera->m[3][2] - self->pos.z) < 12.0f) {
        isNear = 1;
    }

    for (i = 0; i < 5; i++) {
        if (params->trails[i] == 0) {
            params->trails[i] = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(
                0, 0.25f, 0.2f, 0xFFFFFFFF, self, &g_PUHV_trail_ofs[i], -1, 0x7E, 0.0f, 3, 1);
            if (params->trails[i] != 0) {
                Copy(&params->trails[i]->axis, g_PUHV_trail_axis + i);
                params->trails[i]->unk_00 = 0;
            }
        }
        if (params->trails[i] != 0) {
            Particle *trail = params->trails[i];
            VEC3 *offset = &trail->offset;

            if (isNear) {
                SimpleFlame_Spawn__FUiPC4VEC4T1ffUiUifffP7MATRIX414DRAW_BlendModeUi(
                    1, &trail->pos, &G_ZeroVector, 0.0f, 0.05f, 0xFFFF8080, 0xFF8080, 0.5f, 0.0f, 0.05f, 0, 3, 0x108);
            }
            offset->y -= 0.5f;
            VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(offset, offset, &trail->axis, 0.1f);
            offset->y += 0.5f;
            MobyOffsetGlow_Update__FP8Particle(params->trails[i]);
        }
    }
}
