/* PowerupHealth_UpdateSphereEffect__FP4Moby -- 1504 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Animates the glowing sphere around a health pickup: pulses its core and
 * halo glows and spins the trail glows, which shed small flames near the
 * camera. Pickups far from the camera or behind it are skipped. The
 * camera-updated flag is tested twice when the camera matrix is chosen; the
 * retail code reads and tests it twice as well.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;
    VEC4 up;
    VEC4 fwd;
    VEC4 pos;
} MATRIX4;

typedef struct Particle {
    int field_00;       /* 0x00 */
    char pad_04[4];
    unsigned int color; /* 0x08 */
    VEC4 pos;           /* 0x0C */
    char pad_1C[8];
    VEC4 offset;        /* 0x24 */
    char pad_34[0x10];
    VEC3 axis;          /* 0x44 */
} Particle;

typedef struct PowerupHealthParams {
    Particle *trail[5]; /* 0x00 */
    char pad_14[0xC];
    Particle *haloA;    /* 0x20 */
    Particle *haloB;    /* 0x24 */
    Particle *coreA;    /* 0x28 */
    Particle *coreB;    /* 0x2C */
    char pad_30[0x14];
    float phase;        /* 0x44 */
} PowerupHealthParams;

typedef struct PowerupHealthState {
    char pad_00[0x28];
    unsigned int updates; /* 0x28 */
} PowerupHealthState;

typedef struct Moby {
    MATRIX4 matrix;              /* 0x00 */
    char pad_40[0x14];
    PowerupHealthParams *params; /* 0x54 */
    PowerupHealthState *state;   /* 0x58 */
} Moby;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern const VEC4 G_ZeroVector;
extern VEC4 g_powerupHealth_ofs;
extern const VEC3 g_powerupHealth_trail_axis[5];
extern const VEC4 g_powerupHealth_trail_ofs[5];

extern float fmodf(float x, float y);
extern float sinf(float x);
extern Particle *MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(
    int system, float size, float spin, unsigned int color, Moby *moby, const VEC4 *offset, int life,
    unsigned int texture, float angle, int blend, unsigned char depthTest);
extern void MobyOffsetGlow_Update__FP8Particle(Particle *particle);
extern void SimpleFlame_Spawn__FUiPC4VEC4T1ffUiUifffP7MATRIX414DRAW_BlendModeUi(
    unsigned int system, const VEC4 *pos, const VEC4 *velocity, float drag, float size, unsigned int color,
    unsigned int colorEnd, float life, float spin, float sizeEnd, MATRIX4 *mtx, int blend,
    unsigned int flags);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, VEC3 *axis, float angle);

#define TWO_PI 6.28318548f
#define ABS(x) __builtin_fabsf(x)

static __inline__ const MATRIX4 *GetUpdatedCamera(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC4 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float WrapAngle(float angle)
{
    angle = fmodf(angle, TWO_PI);
    if (angle < 0.0f) {
        angle += TWO_PI;
    }
    return angle;
}

void PowerupHealth_UpdateSphereEffect__FP4Moby(Moby *self)
{
    PowerupHealthParams *params = self->params;
    PowerupHealthState *state = self->state;
    const MATRIX4 *camera;
    VEC3 toCamera;
    float pulse;
    int nearCamera;
    unsigned int i;

    if (GetUpdatedCamera() != 0) {
        camera = GetUpdatedCamera();
    } else {
        camera = &g_identityMatrix;
    }
    Subtract(&toCamera, &camera->pos, &self->matrix.pos);
    if ((ABS(toCamera.x) > 24.0f || ABS(toCamera.y) > 24.0f || ABS(toCamera.z) > 24.0f)
        && state->updates > 30) {
        return;
    }
    if (Dot(&camera->fwd, &toCamera) > 0.0f) {
        return;
    }
    state->updates++;

    params->phase = WrapAngle(params->phase + 0.017f);
    pulse = sinf(params->phase);
    g_powerupHealth_ofs.y = pulse * 0.05f + 0.5f;

    if (params->coreA == 0) {
        params->coreA = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(
            1, 0.4f, 0.0f, 0xFFFF4040, self, &g_powerupHealth_ofs, -1, 0xA5, 0.0f, 1, 1);
        if (params->coreA != 0) {
            params->coreA->field_00 = 0;
        }
    } else {
        MobyOffsetGlow_Update__FP8Particle(params->coreA);
    }

    if (params->coreB == 0) {
        params->coreB = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(
            0, 0.4f, 0.02f, 0x60FF4040, self, &g_powerupHealth_ofs, -1, 0x54, 0.0f, 3, 1);
        if (params->coreB != 0) {
            params->coreB->field_00 = 0;
        }
    } else {
        MobyOffsetGlow_Update__FP8Particle(params->coreB);
    }

    if (params->haloA == 0) {
        params->haloA = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(
            1, 0.45f, -0.05f, 0x00FF8080, self, &g_powerupHealth_ofs, -1, 0xA6, 0.0f, 1, 1);
        if (params->haloA != 0) {
            params->haloA->field_00 = 0;
        }
    }
    if (params->haloA != 0) {
        params->haloA->color = ((unsigned int)(pulse * 110.0f + 145.0f) << 24) | 0xFF8080;
        MobyOffsetGlow_Update__FP8Particle(params->haloA);
    }

    if (params->haloB == 0) {
        params->haloB = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(
            0, 0.45f, 0.05f, 0x00FF8080, self, &g_powerupHealth_ofs, -1, 0xA6, 0.0f, 3, 1);
        if (params->haloB != 0) {
            params->haloB->field_00 = 0;
        }
    }
    if (params->haloB != 0) {
        params->haloB->color = ((unsigned int)(pulse * 110.0f + 145.0f) << 24) | 0xFF8080;
        MobyOffsetGlow_Update__FP8Particle(params->haloB);
    }

    nearCamera = ABS(camera->pos.x - self->matrix.pos.x) < 12.0f
        && ABS(camera->pos.y - self->matrix.pos.y) < 12.0f
        && ABS(camera->pos.z - self->matrix.pos.z) < 12.0f;

    for (i = 0; i < 5; i++) {
        if (params->trail[i] == 0) {
            params->trail[i] = MobyOffsetGlow_Spawn__FiffUiP4MobyPC4VEC4iUif14DRAW_BlendModeb(
                0, 0.25f, 0.2f, 0xFFFFFFFF, self, &g_powerupHealth_trail_ofs[i], -1, 0x7E, 0.0f, 3, 1);
            if (params->trail[i] != 0) {
                CopyVec3(&params->trail[i]->axis, &g_powerupHealth_trail_axis[i]);
                params->trail[i]->field_00 = 0;
            }
        }
        if (params->trail[i] != 0) {
            Particle *glow = params->trail[i];
            VEC3 *offset = (VEC3 *)&glow->offset;

            if (nearCamera) {
                SimpleFlame_Spawn__FUiPC4VEC4T1ffUiUifffP7MATRIX414DRAW_BlendModeUi(
                    1, &glow->pos, &G_ZeroVector, 0.0f, 0.05f, 0xFFFF8080, 0x00FF8080, 0.5f, 0.0f, 0.05f, 0,
                    3, 0x108);
            }
            offset->y -= 0.5f;
            VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(offset, offset, &glow->axis, 0.1f);
            offset->y += 0.5f;
            MobyOffsetGlow_Update__FP8Particle(params->trail[i]);
        }
    }
}

