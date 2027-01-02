/* Submarine_Update__FP4Mobyf -- 940 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the submarine: the button starts a cut camera and its ride along the curve, after
 * which its holder can be shot; when the holder is gone the submarine falls.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    float posW;                     /* 0x3C */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct SubmarineParams {
    Moby *holder;                   /* 0x00 */
    struct Curve *curve;            /* 0x04 */
    Moby *button;                   /* 0x08 */
    float cameraAngle;              /* 0x0C */
} SubmarineParams;

typedef struct SubmarineState {
    int unk_00;                     /* 0x00 */
    WorldGridTransientLink link;    /* 0x04 */
    unsigned char curveIndex;       /* 0x1C */
    char pad_1D[3];
    int hintTime;                   /* 0x20 */
    unsigned int sound;             /* 0x24 */
} SubmarineState;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct SubmarineHolderParams {
    Moby *target;                   /* 0x00 */
} SubmarineHolderParams;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

/* The pointer to the player in control. */
typedef struct PlayerRef {
    PLAYER *player;                 /* 0x00 */
} PlayerRef;

typedef void (*CameraUpdateFn)(float *a, float *b, int system, void *arg);

extern PlayerRef g_pActivePlayer;
extern SOUND_ASSET_HANDLE D_L29_003C4E90;
extern MATRIX4 D_L29_003C84B8;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;

extern int ButtonWallMounted_WasPressed__FP4Moby(Moby *button);
extern void ButtonWallMounted_SetHandled__FP4Moby(Moby *button);
extern void MOBY_SetEnemyCanUpdate__Fb(int enable);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
    float volume, float pitch, int a4, float distance, unsigned char a6, int a7);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void CAMDRIVER_MakeMatrix__FP7MATRIX4PC4VEC3fffff(MATRIX4 *out, const VEC3 *target, float yaw,
    float pitch, float distance, float height, float roll);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int system, void *arg);
extern void CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int system,
    CameraUpdateFn update, void *arg);
extern void CAMERA_PopSystemUpdate__F14CameraSystemID(int system);
extern int GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(VEC3 *pos, const struct Curve *curve,
    unsigned char *index, float speed, int a4, VEC3 *dir, float *distance, int a7);
extern int GU_CameraHint__FPC4VEC3PifP6PLAYER(const VEC3 *pos, int *time, float range, PLAYER *player);
extern void SubmarineHolder_BecomeTargetable__FP4Moby(Moby *holder);
extern void SubmarineHolder_Move__FP4MobyP4VEC3(Moby *holder, VEC3 *delta);
extern void Submarine_Moved__FP4Moby(Moby *self);
extern void Submarine_FallAndAsplode__FP4Moby(Moby *self);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    VEC3 d;

    VEC_Sub(&d, a, b);
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

/* Sounds are heard from this place until the override is taken back. */
static __inline__ void OverrideListener(const MATRIX4 *matrix)
{
    g_update_listener_override = 1;
    g_update_listener_overrideMat = *matrix;
}

void Submarine_Update__FP4Mobyf(Moby *self, float dt)
{
    SubmarineState *state = self->state;
    SubmarineParams *params = self->params;
    VEC3 pos;
    VEC3 delta;

    switch (self->mode) {
    case 0:
        if (ButtonWallMounted_WasPressed__FP4Moby(params->button)) {
            Moby *target;

            self->mode = 1;
            MOBY_SetEnemyCanUpdate__Fb(0);
            target = ((SubmarineHolderParams *)params->holder->params)->target;
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L29_003C4E90, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            pos.x = target->matrix.pos.x;
            pos.z = target->matrix.pos.z;
            pos.y = self->matrix.pos.y;
            OverrideListener(GetCameraMatrix());
            CAMDRIVER_MakeMatrix__FP7MATRIX4PC4VEC3fffff(&D_L29_003C84B8, &pos, params->cameraAngle, 0.0f, 14.0f, 3.0f, 0.0f);
            CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0,
                CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &D_L29_003C84B8);
        }
        break;
    case 1:
        VEC_Copy(&pos, &self->matrix.pos);
        if (GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(&self->matrix.pos, params->curve, &state->curveIndex, 0.25f, 1, 0, 0, 1)) {
            SubmarineHolder_BecomeTargetable__FP4Moby(params->holder);
            ButtonWallMounted_SetHandled__FP4Moby(params->button);
            self->mode = 2;
            MOBY_StopSound__FUi(state->sound);
        }
        VEC_Sub(&delta, &self->matrix.pos, &pos);
        SubmarineHolder_Move__FP4MobyP4VEC3(params->holder, &delta);
        Submarine_Moved__FP4Moby(self);
        break;
    case 2:
        self->timer += 1.0f / 25.0f;
        if (self->timer > 0.5f) {
            MOBY_SetEnemyCanUpdate__Fb(1);
            CAMERA_PopSystemUpdate__F14CameraSystemID(0);
            g_update_listener_override = 0;
            self->mode = 3;
        }
        /* fall through */
    case 3:
        if (params->holder != 0 && !(params->holder->flags & 1))
            params->holder = 0;
        if (params->holder == 0)
            Submarine_FallAndAsplode__FP4Moby(self);
        VEC_Copy(&pos, &g_pActivePlayer.player->pos);
        if (DistanceSquared(&self->matrix.pos, &pos) <= 625.0f)
            GU_CameraHint__FPC4VEC3PifP6PLAYER(&self->matrix.pos, &state->hintTime, 30.0f, 0);
        break;
    }
}
