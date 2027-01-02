/* GRINDRAIL_UpdateSubstates__FP7RATCHET -- 4932 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the current grind rail substate of the ratchet: follows the rail, jumps,
 * is hurt or switches a gate, then moves him and copies his matrix to his moby.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby {
    VEC4 left;                  /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} Moby;

typedef struct Curve Curve;
typedef struct SND_Positional SND_Positional;

typedef struct GrindRailData {
    char pad_00[0x10];
    Curve *path;                /* 0x10 */
    float speed;                /* 0x14 */
    Curve *branches[1];         /* 0x18 */
} GrindRailData;

typedef struct GrindRail {
    char pad_00[0x54];
    GrindRailData *data;        /* 0x54 */
} GrindRail;

typedef struct RATCHET {
    VEC4 left;                  /* 0x000 */
    VEC4 up;                    /* 0x010 */
    VEC4 forward;               /* 0x020 */
    VEC4 pos;                   /* 0x030 */
    char pad_040[0xB8];
    VEC4 dir;                   /* 0x0F8 */
    VEC4 dirTarget;             /* 0x108 */
    VEC4 dirSpeed;              /* 0x118 */
    char pad_128[0xC];
    float speed;                /* 0x134 */
    float speedTarget;          /* 0x138 */
    float speedRate;            /* 0x13C */
    float accel;                /* 0x140 */
    float decel;                /* 0x144 */
    float maxRate;              /* 0x148 */
    char pad_14C[0x18];
    float field_164;            /* 0x164 */
    char pad_168[0x6C];
    float field_1D4;            /* 0x1D4 */
    float field_1D8;            /* 0x1D8 */
    float field_1DC;            /* 0x1DC */
    char pad_1E0[0x80];
    Moby *moby;                 /* 0x260 */
    char pad_264[0x10];
    float health;               /* 0x274 */
    char pad_278[0x144];
    int anim;                   /* 0x3BC */
    char pad_3C0[0x6F6];
    unsigned short nextState;   /* 0xAB6 */
    char pad_AB8[2];
    unsigned short substate;    /* 0xABA */
    char pad_ABC[0x22C];
    unsigned int railFlags;     /* 0xCE8 */
    VEC3 exitPos;               /* 0xCEC */
    char pad_CF8[4];
    int node;                   /* 0xCFC */
    float field_D00;            /* 0xD00 */
    float field_D04;            /* 0xD04 */
    float field_D08;            /* 0xD08 */
    VEC3 railSpeed;             /* 0xD0C */
    GrindRail *rail;            /* 0xD18 */
    VEC3 railPos;               /* 0xD1C */
    float jumpHeight;           /* 0xD28 */
    float jumpSpeed;            /* 0xD2C */
    float gravity;              /* 0xD30 */
    float fallHeight;           /* 0xD34 */
    int nextSubstate;           /* 0xD38 */
    int branch;                 /* 0xD3C */
    float blendTime;            /* 0xD40 */
    float hitTimer;             /* 0xD44 */
    float knockback;            /* 0xD48 */
    char pad_D4C[0x14];
    Moby *gate;                 /* 0xD60 */
    SND_Positional *railSound;  /* 0xD64 */
} RATCHET;

extern unsigned char g_grindrail_draw_rail;
extern unsigned char D_L03_00296A27;
extern unsigned char D_L03_003DDE10;
extern unsigned char g_grindrail_inGrindlock;
extern unsigned char g_update_shadows;

extern float sqrtf(float x);
extern void GU_GetPathOfs__FP4VEC3PC5CurvefPfPiT3b(VEC3 *out, const Curve *path, float ofs, float *a, int *node, float *b, int clamp);
extern void DEBUGDRAW_DrawSphere__FPC4VEC3fUi(const VEC3 *pos, float r, unsigned int color);
extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);
extern void GU_AccelDescel2__FPffT0fff(float *cur, float target, float *vel, float accel, float decel, float maxSpeed);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *up, const VEC3 *forward);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int func_L03_1377D0(VEC3 *out, RATCHET *self, Curve *path, float speed);
extern int func_L03_1379C0(RATCHET *self, Curve *path, int ended);
extern void GRINDRAIL_HandleControls__FP7RATCHET(RATCHET *self);
extern int func_L03_134F90(VEC4 *out, Curve *path, int node, float dist);
extern void func_L03_136838(RATCHET *self);
extern void func_L03_134C50(RATCHET *self, VEC3 *from, VEC3 *to, VEC4 *dir);
extern void GrindrailController_PlaySound__FP4Moby17Grindrail_SoundID(Moby *moby, int id);
extern void GrindrailController_PlaySound__FPP14SND_PositionalP4Moby17Grindrail_SoundID(SND_Positional **sound, Moby *moby, int id);
extern void RATCHET_JumpApplyGrav__FP7RATCHETf(RATCHET *self, float gravity);
extern void RATCHET_JumpSetPhase__FP7RATCHET(RATCHET *self);
extern void RATCHET_JumpFallCheckLanding__FP7RATCHET(RATCHET *self);
extern void PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(RATCHET *self, VEC4 *dir, float speed);
extern void PLAYER_SlerpForwardGainDamp__FP6PLAYER(RATCHET *self);
extern void GrindrailGate_Diverge__FP4Moby(Moby *gate);
extern void GrindrailGate_Converge__FP4MobyPC4VEC3(Moby *gate, const VEC3 *pos);
extern void func_L03_137B88(RATCHET *self, VEC3 *pos, int onRail);
extern void func_L03_137130(RATCHET *self, VEC3 *move, Curve *path);

static __inline__ void AccelPos(VEC3 *cur, VEC3 *target, VEC3 *vel, float accel, float decel, float maxSpeed)
{
    GU_AccelDescel__FPffT0fff(&cur->x, target->x, &vel->x, accel, decel, maxSpeed);
    GU_AccelDescel__FPffT0fff(&cur->y, target->y, &vel->y, accel, decel, maxSpeed);
    GU_AccelDescel__FPffT0fff(&cur->z, target->z, &vel->z, accel, decel, maxSpeed);
}

static __inline__ void AccelDir(VEC4 *cur, VEC4 *target, VEC4 *vel, float accel, float decel, float maxSpeed)
{
    GU_AccelDescel2__FPffT0fff(&cur->x, target->x, &vel->x, accel, decel, maxSpeed);
    GU_AccelDescel2__FPffT0fff(&cur->y, target->y, &vel->y, accel, decel, maxSpeed);
    GU_AccelDescel2__FPffT0fff(&cur->z, target->z, &vel->z, accel, decel, maxSpeed);
}

static __inline__ void Normalize(VEC4 *out, VEC4 *v)
{
    float len2;
    float len;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367432e-07f)
        return;
    len = sqrtf(len2);
    inv = 1.0f / len;
    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
}

static __inline__ void Copy(VEC4 *out, VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(VEC3 *out, VEC3 *a, VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Lerp(VEC3 *out, VEC3 *a, VEC3 *b, float t)
{
    float s = 1.0f - t;

    out->x = a->x * s + b->x * t;
    out->y = a->y * s + b->y * t;
    out->z = a->z * s + b->z * t;
}

static __inline__ void UpdateDir(RATCHET *self)
{
    AccelDir(&self->dir, &self->dirTarget, &self->dirSpeed, 0.1f, 0.2f, 0.4f);
    Normalize(&self->dir, &self->dir);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3((VEC3 *)&self->left, (VEC3 *)&self->up, (VEC3 *)&self->dir);
    Copy(&self->forward, &self->dir);
}

static __inline__ void CopyMatrixToMoby(RATCHET *self)
{
    Moby *moby = self->moby;

    moby->forward.x = self->forward.x;
    moby->forward.y = self->forward.y;
    moby->forward.z = self->forward.z;
    moby->forward.w = self->forward.w;
    moby->left.x = self->left.x;
    moby->left.y = self->left.y;
    moby->left.z = self->left.z;
    moby->left.w = self->left.w;
    moby->up.x = self->up.x;
    moby->up.y = self->up.y;
    moby->up.z = self->up.z;
    moby->up.w = self->up.w;
    moby->pos.x = self->pos.x;
    moby->pos.y = self->pos.y;
    moby->pos.z = self->pos.z;
    moby->pos.w = self->pos.w;
}

void GRINDRAIL_UpdateSubstates__FP7RATCHET(RATCHET *self)
{
    VEC3 target;
    VEC3 pos;
    VEC3 move;
    VEC3 gatePos;
    GrindRailData *data;
    Curve *path;
    int onRail;
    int ended;

    if (self->rail == 0) {
        return;
    }
    data = self->rail->data;
    if (self->branch >= 0) {
        path = data->branches[self->branch];
    } else {
        path = data->path;
    }
    self->railFlags &= ~1;
    if (g_grindrail_draw_rail || D_L03_00296A27) {
        float a = self->field_D04;
        int node = self->node;
        float b = self->field_D00;

        GU_GetPathOfs__FP4VEC3PC5CurvefPfPiT3b(&target, path, self->field_D08, &a, &node, &b, 0);
        DEBUGDRAW_DrawSphere__FPC4VEC3fUi(&target, 0.25f, 0xFFFF00FF);
    }
    onRail = 0;
    switch (self->substate) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
        self->railFlags |= 1;
        ended = func_L03_1377D0(&pos, self, path, data->speed);
        target = pos;
        if (self->substate == 2) {
            Lerp(&pos, &pos, &self->railPos, self->blendTime / 60.0f);
            self->blendTime -= 1.0f;
            if (self->blendTime <= 0.0f) {
                self->blendTime = 0.0f;
                self->substate = 3;
            }
        }
        if (func_L03_1379C0(self, path, ended)) {
            if (self->substate < 2 || self->substate > 4) {
                self->jumpSpeed = 0.0f;
            }
            self->nextSubstate = 5;
            self->fallHeight = pos.y;
        } else {
            GRINDRAIL_HandleControls__FP7RATCHET(self);
            move = self->railPos;
            func_L03_134F90(&self->dirTarget, path, self->node, 0.015625f);
            onRail = 1;
            AccelPos(&self->railPos, &pos, &self->railSpeed, 0.2f, 0.4f, 0.8f);
            UpdateDir(self);
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 0)) {
                if (self->anim == 0x46) {
                    self->nextSubstate = 1;
                }
                if (self->anim == 0x45 || self->anim == 0x46) {
                    self->anim = 0x42;
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0x42, 0.25f, 0, 1, 0.0f);
                }
            }
            if (self->substate == 6) {
                func_L03_136838(self);
            }
            if (self->substate == 1 || self->substate == 6) {
                func_L03_134C50(self, &move, &self->railPos, &self->dir);
                if (self->railSound == 0 && !D_L03_003DDE10) {
                    GrindrailController_PlaySound__FP4Moby17Grindrail_SoundID(self->moby, 2);
                    GrindrailController_PlaySound__FPP14SND_PositionalP4Moby17Grindrail_SoundID(&self->railSound, self->moby, 0);
                }
            }
        }
        if (self->substate >= 2 && self->substate <= 4) {
            self->jumpHeight += self->jumpSpeed;
            self->jumpSpeed -= self->gravity;
            if (self->jumpHeight < 0.0f) {
                if (!D_L03_003DDE10) {
                    GrindrailController_PlaySound__FP4Moby17Grindrail_SoundID(self->moby, 2);
                }
                self->jumpHeight = 0.0f;
                self->nextSubstate = 1;
                self->anim = 0x42;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0x42, 0.25f, 0, 1, 0.0f);
            }
        }
        break;
    case 9:
        AccelPos(&self->railPos, &self->exitPos, &self->railSpeed, 0.05f, 0.4f, 0.8f);
        UpdateDir(self);
        if (__builtin_fabsf(self->railSpeed.x) < 0.01f && __builtin_fabsf(self->railSpeed.y) < 0.01f && __builtin_fabsf(self->railSpeed.z) < 0.01f) {
            if (self->health <= 0.0f || g_grindrail_inGrindlock) {
                self->nextState = 0x26;
            } else {
                self->nextState = 0;
                self->anim = 0;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0, 0.4f, 0, 1, 0.0f);
            }
            self->field_1DC = 0.0f;
            self->field_1D8 = self->field_1D4 = self->railPos.y + self->jumpHeight;
        }
        break;
    case 5:
        self->railFlags |= 1;
        UpdateDir(self);
        RATCHET_JumpApplyGrav__FP7RATCHETf(self, -self->gravity);
        RATCHET_JumpSetPhase__FP7RATCHET(self);
        RATCHET_JumpFallCheckLanding__FP7RATCHET(self);
        GU_AccelDescel__FPffT0fff(&self->speed, self->speedTarget, &self->speedRate, self->accel, self->decel, self->maxRate);
        PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(self, &self->dirTarget, self->speed);
        self->field_164 = 1.0f;
        PLAYER_SlerpForwardGainDamp__FP6PLAYER(self);
        CopyMatrixToMoby(self);
        if (g_grindrail_inGrindlock && self->fallHeight - self->pos.y > 1.0f) {
            self->nextState = 0x26;
        }
        return;
    case 7:
        self->hitTimer = 12.5f;
        func_L03_1377D0(&pos, self, path, -self->knockback);
        target = pos;
        onRail = 1;
        func_L03_134F90(&self->dirTarget, path, self->node, 0.015625f);
        AccelPos(&self->railPos, &pos, &self->railSpeed, 0.2f, 0.4f, 0.8f);
        UpdateDir(self);
        self->jumpHeight += self->jumpSpeed;
        self->jumpSpeed -= self->gravity;
        self->jumpHeight = (self->jumpHeight + __builtin_fabsf(self->jumpHeight)) * 0.5f;
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 0) && self->anim == 0x13) {
            if (self->health <= 0.0f) {
                self->nextState = 0x26;
            } else if (self->jumpHeight <= 0.0f) {
                self->jumpHeight = 0.0f;
                self->nextSubstate = 1;
                self->anim = 0x42;
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0x42, 0.25f, 0, 1, 0.0f);
            }
        }
        break;
    case 8:
        self->hitTimer = 12.5f;
        func_L03_1377D0(&pos, self, path, -self->knockback);
        target = pos;
        onRail = 1;
        func_L03_134F90(&self->dirTarget, path, self->node, 0.015625f);
        AccelPos(&self->railPos, &pos, &self->railSpeed, 0.2f, 0.4f, 0.8f);
        UpdateDir(self);
        if ((MOBY_GetMobyAnimTime__FPC4Moby(self->moby) > 0.8f || MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 0)) && self->anim == 0x3D) {
            if (self->health <= 0.0f) {
                self->nextState = 0x26;
            } else {
                if (self->jumpHeight > 0.0f) {
                    self->nextSubstate = 4;
                    self->anim = 5;
                } else {
                    self->nextSubstate = 1;
                    self->anim = 0x42;
                }
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, self->anim, 0.25f, 0, 1, 0.0f);
            }
            GrindrailGate_Diverge__FP4Moby(self->gate);
        } else {
            gatePos.x = self->pos.x;
            gatePos.y = self->pos.y + 0.75f;
            gatePos.z = self->pos.z;
            GrindrailGate_Converge__FP4MobyPC4VEC3(self->gate, &gatePos);
        }
        break;
    }
    Copy((VEC4 *)&pos, &self->pos);
    Copy(&self->pos, (VEC4 *)&self->railPos);
    self->pos.y += self->jumpHeight;
    func_L03_137B88(self, &target, onRail);
    self->hitTimer -= 1.0f;
    if (self->hitTimer < 0.0f) {
        Sub(&move, (VEC3 *)&self->pos, &pos);
        func_L03_137130(self, &move, path);
    }
    CopyMatrixToMoby(self);
    if (g_grindrail_inGrindlock) {
        g_update_shadows = 0;
    }
}
