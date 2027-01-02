/* func_L05_0D1C00 -- 3712 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Puts the giant robot in a new mode: leaves the current one, starts the animation of
 * the new one and resets the timers, targets, player and camera that go with it.
 * The retail code itself adds 0 to the height of the camera and of the beam starts, and
 * tests unk_42 a second time to store its truth value; both are kept.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct PAR_Group PAR_Group;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[4];
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[8];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

/* The active player, read again at every use. */
typedef struct ActivePlayer {
    PLAYER *player;                 /* 0x00 */
} ActivePlayer;

typedef struct Path {
    int count;                      /* 0x00 */
    VEC4 *points;                   /* 0x04 */
} Path;

typedef struct ZillaBotParams {
    char pad_00[8];
    Path *path;                     /* 0x08 */
    char pad_0C[0x14];
    Moby *targets[3];               /* 0x20 */
    char pad_2C[0x14];
    MATRIX4 *endPlayerMatrix;       /* 0x40 */
    MATRIX4 *endCameraMatrix;       /* 0x44 */
} ZillaBotParams;

typedef struct ZillaBotState {
    char pad_000[0x6C];
    char group[0x68];               /* 0x06C */
    VEC3 beamStart[3];              /* 0x0D4 */
    VEC3 beamEnd[3];                /* 0x0F8 */
    VEC2 velocity;                  /* 0x11C */
    VEC2 startPos;                  /* 0x124 */
    VEC2 attackPos;                 /* 0x12C */
    VEC3 anchor;                    /* 0x134 */
    float startHeight;              /* 0x140 */
    char pad_144[0x14];
    float unk_158;                  /* 0x158 */
    char pad_15C[0x30];
    float unk_18C;                  /* 0x18C */
    char pad_190[0xC];
    unsigned char level;            /* 0x19C */
    unsigned char shielded;         /* 0x19D */
    unsigned char stage;            /* 0x19E */
    unsigned char unk_19F;          /* 0x19F */
    char pad_1A0[2];
    unsigned char unk_1A2;          /* 0x1A2 */
    char pad_1A3;
    unsigned char previousMode;     /* 0x1A4 */
    char pad_1A5[2];
    unsigned char nextAttack;       /* 0x1A7 */
    char pad_1A8;
    unsigned char attackCount;      /* 0x1A9 */
    unsigned char lastAttack;       /* 0x1AA */
    unsigned char lastBeamAttack;   /* 0x1AB */
    char pad_1AC[2];
    unsigned char invulnerable;     /* 0x1AE */
} ZillaBotState;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short unk_42;          /* 0x42 */
} GlobalVars;

extern ActivePlayer g_pActivePlayer;
extern GlobalVars *pGV;
extern const VEC3 G_UpVector;
extern VEC3 G_LeftVector;
extern const VEC3 G_BackVector;
extern VEC3 g_zeroVec3;
extern unsigned char D_L05_0020362C;
extern const float D_L05_00238E38[];
extern const float D_L05_00238E3C;
extern const VEC3 D_L05_00238EC8;
extern const VEC3 D_L05_00238F18;
extern MATRIX4 D_L05_00337510;

extern float sqrtf(float x);
extern void ZillaBotBeam_Stop__Fv(void);
extern void ZillaBotMissile_DestroyAll__Fv(void);
extern int ZillaBot_GetNextAttack__FP4Moby(Moby *self);
extern void ZillaBot_SetupRelocatePos__FP4Moby(Moby *self);
extern void ZillaBot_GetMegaBeamAttackPos__FP4MobyP4VEC2(Moby *self, VEC2 *out);
extern void ZillaBot_DamageBuildingsNearPoint__FPC4VEC4(const VEC4 *point);
extern void GCP_DisableGearsOfWarStyleCoverSystem__FP6PLAYER(PLAYER *player);
extern void GCP_EnableGearsOfWarStyleCoverSystem__FP6PLAYER(PLAYER *player);
extern void GCP_SetYawGoal__FP6PLAYERf(PLAYER *player, float yaw);
extern void GCP_Stop__FP6PLAYER(PLAYER *player);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC3 *position);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern void PAR_ClearGroup__FP9PAR_Group(PAR_Group *group);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a,
                                               int b, float start);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern float *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in,
                                                                         int id, void *arg);
extern void CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
    int id, float *(*update)(float *, float *, int, void *), void *arg);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ const VEC3 *GetPosition(const Moby *moby)
{
    return (const VEC3 *)&moby->matrix.pos;
}

static __inline__ void CopyPoint(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

static __inline__ void CopyXZ(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Normalize(VEC4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.5367431640625e-07f)) {
        Scale(v, 1.0f / sqrtf(square));
    }
}

/* Turns a matrix to a point and completes the right and up axes. */
static __inline__ void LookAt(MATRIX4 *m, const VEC4 *target, const VEC3 *up)
{
    Subtract(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    m->forward.w = 0.0f;
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

void func_L05_0D1C00(Moby *self, unsigned char mode)
{
    ZillaBotParams *params = self->params;
    ZillaBotState *state = self->state;

    self->flags &= ~0x800;
    state->unk_1A2 = 0;
    self->flags &= ~0x400;
    state->invulnerable = 0;
    ZillaBotBeam_Stop__Fv();
    if (self->mode == 9) {
        GCP_DisableGearsOfWarStyleCoverSystem__FP6PLAYER(g_pActivePlayer.player);
    }

    switch (mode) {
    case 1:
        state->nextAttack = ZillaBot_GetNextAttack__FP4Moby(self);
        if (self->matrix.pos.y > D_L05_00238E38[state->level] + 0.00001f) {
            ZillaBot_SetupRelocatePos__FP4Moby(self);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 7, 0.125f, 0, 1, 0.0f);
        } else {
            self->phase = 0;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 28, 0.125f, 0, 1, 0.0f);
        }
        break;
    case 2:
        state->attackCount++;
        state->lastAttack = 2;
        state->unk_19F = 0;
        self->phase = 0;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 21, 0.125f, 0, 1, 0.0f);
        break;
    case 3:
        state->attackCount++;
        state->lastAttack = 3;
        self->phase = 0;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 24, 0.125f, 0, 1, 0.0f);
        break;
    case 4:
        if (self->mode == 9 && self->phase == 2) {
            PAR_ClearGroup__FP9PAR_Group((PAR_Group *)state->group);
        }
        self->phase = 0;
        if (state->shielded) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 12, 0.125f, 0, 1, 0.0f);
        } else {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 14, 0.125f, 0, 1, 0.0f);
        }
        self->timer = 50.0f * (1.0f / 25.0f);
        state->unk_1A2 = 1;
        break;
    case 5:
        if (state->shielded) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 8, 0.125f, 0, 1, 0.0f);
        } else {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 9, 0.125f, 0, 1, 0.0f);
        }
        break;
    case 6: {
        VEC4 playerPos;
        VEC4 robotPos;
        VEC4 lookPos;
        Path *path = params->path;
        PLAYER *player = g_pActivePlayer.player;

        CopyPoint(&robotPos, &path->points[1]);
        CopyPoint(&playerPos, &path->points[0]);
        PLAYER_SetPosition__FPC4VEC3((const VEC3 *)&playerPos);
        LookAt(&player->moby->matrix, &robotPos, &G_UpVector);
        SetAffine(&player->moby->matrix);

        CopyXZ(&self->matrix.pos, (const VEC3 *)&path->points[1]);
        self->matrix.pos.y = D_L05_00238E38[state->level] + 7.5f;
        LookAt(&self->matrix, &playerPos, &G_UpVector);
        SetAffine(&self->matrix);
        GCP_SetYawGoal__FP6PLAYERf(player, 3.0f);
        GCP_Stop__FP6PLAYER(player);

        AddScaled(&D_L05_00337510.pos, &self->matrix.pos, &self->matrix.forward, 15.0f);
        D_L05_00337510.pos.y += 0.0f;
        CopyPoint(&lookPos, &self->matrix.pos);
        lookPos.y = self->matrix.pos.y + 9.0f;
        LookAt(&D_L05_00337510, &lookPos, &G_UpVector);
        CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
            0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &D_L05_00337510);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 5, 0.125f, 0, 1, 0.0f);
        CONTROLLER_SetActiveContext__FUi(0);
        self->flags |= 0x400;
        ZillaBotMissile_DestroyAll__Fv();
        self->phase = 0;
        if (pGV->unk_42 != 0) {
            D_L05_0020362C = pGV->unk_42 != 0;
            pGV->unk_42 = 0;
        }
        break;
    }
    case 7:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 7, 0.125f, 0, 1, 0.0f);
        Copy(&state->anchor, (const VEC3 *)&self->matrix.pos);
        self->timer = 0.0f;
        self->phase = 0;
        break;
    case 8:
        if (state->shielded) {
            unsigned int i;

            for (i = 0; i < 3; i++) {
                Copy(&state->beamStart[i], GetPosition(params->targets[i]));
                state->beamStart[i].y += 0.0f;
                Copy(&state->beamEnd[i], &D_L05_00238EC8);
                state->beamEnd[i].y += 16.0f;
            }
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 7, 0.125f, 0, 1, 0.0f);
            Copy(&state->anchor, (const VEC3 *)&self->matrix.pos);
            self->timer = 0.0f;
            self->phase = 3;
        } else {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 7, 0.125f, 0, 1, 0.0f);
            self->phase = 0;
        }
        break;
    case 9:
        GCP_EnableGearsOfWarStyleCoverSystem__FP6PLAYER(g_pActivePlayer.player);
        state->attackCount = 0;
        state->lastBeamAttack = 9;
        state->lastAttack = 9;
        self->phase = 0;
        self->timer = 0.0f;
        if (self->mode != 4 && self->mode != 5) {
            state->unk_158 = 0.1f;
        }
        if (state->previousMode != 1) {
            ZillaBot_GetMegaBeamAttackPos__FP4MobyP4VEC2(self, &state->attackPos);
        }
        state->startPos.x = self->matrix.pos.x;
        state->startPos.y = self->matrix.pos.z;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 7, 0.125f, 0, 1, 0.0f);
        break;
    case 10:
        self->phase = 0;
        self->timer = 0.0f;
        state->startHeight = self->matrix.pos.y;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 15, 0.125f, 0, 1, 0.0f);
        self->anim->speed = 0.5f;
        state->velocity.x = g_zeroVec3.x;
        state->velocity.y = g_zeroVec3.z;
        break;
    case 11:
        state->attackCount = 0;
        state->lastBeamAttack = 11;
        state->lastAttack = 11;
        self->phase = 0;
        self->timer = 0.0f;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 12:
        if (self->mode == 9 && self->phase == 2) {
            PAR_ClearGroup__FP9PAR_Group((PAR_Group *)state->group);
        }
        self->timer = 0.0f;
        self->phase = 0;
        state->unk_18C = 0.0f;
        CopyXZ(&self->matrix.forward, &G_LeftVector);
        CopyXZ(&self->matrix.right, &G_BackVector);
        CopyXZ(&self->matrix.pos, &D_L05_00238F18);
        self->matrix.pos.y = D_L05_00238E3C + 0.5f;
        self->matrix.pos.x += 20.0f;
        PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer.player, params->endPlayerMatrix);
        CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
            0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv,
            params->endCameraMatrix);
        ZillaBot_DamageBuildingsNearPoint__FPC4VEC4(&params->endCameraMatrix->pos);
        CONTROLLER_SetActiveContext__FUi(0);
        self->flags |= 0x408;
        break;
    case 13:
        self->phase = 0;
        self->timer = 0.0f;
        state->unk_19F = 0;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 31, 0.125f, 0, 1, 0.0f);
        break;
    }

    state->previousMode = self->mode;
    self->mode = mode;
}
