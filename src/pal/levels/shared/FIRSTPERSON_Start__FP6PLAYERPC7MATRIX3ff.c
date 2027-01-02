/* FIRSTPERSON_Start__FP6PLAYERPC7MATRIX3ff -- 788 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts the first person view of the player: remembers the player's axes and the camera
 * matrix, sets up the look angles, the eye and the zoom of the view, then hands the
 * camera over to it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct GadgetState {
    char pad_00[0x44];
    int unk_44;                     /* 0x44 */
} GadgetState;

typedef struct FirstPersonFlags {
    unsigned int active : 1;
    unsigned int bit_1 : 1;
    unsigned int bit_2 : 1;
} FirstPersonFlags;

/* A look angle and its speed. */
typedef struct LookAngle {
    float value;                    /* 0x00 */
    float speed;                    /* 0x04 */
} LookAngle;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x538];
    GadgetState *gadgets;           /* 0x574 */
    MATRIX4 view;                   /* 0x578 */
    MATRIX4 aim;                    /* 0x5B8 */
    MATRIX3 axes;                   /* 0x5F8 */
    int viewMode;                   /* 0x61C */
    char pad_620[0x78];
    int unk_698;                    /* 0x698 */
    void *unk_69C;                  /* 0x69C */
    int unk_6A0;                    /* 0x6A0 */
    float fov;                      /* 0x6A4 */
    char pad_6A8[4];
    FirstPersonFlags flags;         /* 0x6AC */
    VEC3 viewPos;                   /* 0x6B0 */
    VEC3 eyePos;                    /* 0x6BC */
    LookAngle yaw;                  /* 0x6C8 */
    LookAngle pitch;                /* 0x6D0 */
    LookAngle aimPitch;             /* 0x6D8 */
    float blend;                    /* 0x6E0 */
    float blendRate;                /* 0x6E4 */
    float nearDepth;                /* 0x6E8 */
    int overlayTexture;             /* 0x6EC */
    int unk_6F0;                    /* 0x6F0 */
    float unk_6F4;                  /* 0x6F4 */
    float unk_6F8;                  /* 0x6F8 */
    char pad_6FC[4];
    float collisionOffset;          /* 0x700 */
    float collisionRadius;          /* 0x704 */
    float unk_708;                  /* 0x708 */
    float unk_70C;                  /* 0x70C */
    VEC3 gunOffset;                 /* 0x710 */
    char pad_71C[0x1C];
    float unk_738;                  /* 0x738 */
    float unk_73C;                  /* 0x73C */
} PLAYER;

/* The holder of the player in control. */
typedef struct PlayerRef {
    PLAYER *player;                 /* 0x00 */
} PlayerRef;

extern PlayerRef g_pActivePlayer;
extern void FIRSTPERSON_SetControlSpeedScaleCallback__FP6PLAYERPFP6PLAYER_f(PLAYER *self, float (*callback)(PLAYER *self));
extern MATRIX4 *CAMERA_GetSystemMatrix__F14CameraSystemID(int id);
extern void func_L01_181988(PLAYER *self, float *yaw, float *pitch, const MATRIX4 *matrix);
extern float CAMERA_GetNearDepth__Fv(void);
extern int CAMERA_ReturnMatrixWithFovUpdateCallback__FPfT014CameraSystemIDPv(float *nearDepth, float *farDepth, int id, void *data);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *update, void *data);

static __inline__ int IsGadgetMode(const PLAYER *player, int mode)
{
    return player->gadgets->unk_44 == mode;
}

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void FIRSTPERSON_Start__FP6PLAYERPC7MATRIX3ff(PLAYER *self, const MATRIX3 *axes, float collisionRadius, float collisionOffset)
{
    float yaw, pitch;
    MATRIX4 *camera;
    float height;

    self->viewMode = 1;
    self->axes = *axes;
    FIRSTPERSON_SetControlSpeedScaleCallback__FP6PLAYERPFP6PLAYER_f(self, 0);
    camera = CAMERA_GetSystemMatrix__F14CameraSystemID(0);
    self->view = *camera;
    func_L01_181988(self, &yaw, &pitch, camera);
    self->aim = self->view;
    self->pitch.value = pitch;
    self->pitch.speed = 0.0f;
    CopyVec3(&self->viewPos, (const VEC3 *)&camera->row[3]);
    self->blend = 1.0f;
    self->blendRate = -(1.0f / (0.6f * 25.0f));
    self->yaw.value = yaw;
    self->yaw.speed = 0.0f;
    self->aimPitch.value = pitch;
    self->aimPitch.speed = 0.0f;
    height = 1.1f;
    if (IsGadgetMode(g_pActivePlayer.player, 1)) {
        height = 0.8f;
    }
    AddScaled(&self->eyePos, &self->pos, &self->axes.row[1], height);
    self->flags.bit_1 = 0;
    SetVec3(&self->gunOffset, -0.25f, -0.5f, 0.0f);
    self->unk_70C = collisionOffset;
    self->unk_708 = collisionRadius;
    self->collisionOffset = collisionOffset;
    self->collisionRadius = collisionRadius;
    self->unk_6F0 = 0;
    self->unk_698 = 0;
    self->unk_738 = 0.0f;
    self->unk_73C = 0.0f;
    self->unk_6F8 = 0.0f;
    self->unk_6F4 = -3.1415927f;
    self->nearDepth = CAMERA_GetNearDepth__Fv();
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixWithFovUpdateCallback__FPfT014CameraSystemIDPv, &self->unk_69C);
}
