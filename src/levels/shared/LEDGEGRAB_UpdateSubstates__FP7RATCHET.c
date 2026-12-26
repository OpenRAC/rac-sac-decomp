/* LEDGEGRAB_UpdateSubstates__FP7RATCHET -- 2212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the current substate of a ledge grab (pull in, hang, shuffle left or
 * right, climb up, jump off) and picks the next one, then checks the wall in
 * front of the ratchet and slides it along the ledge.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct CollSurfaceInfo {
    char pad_00[0x14];
    int type;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct LineSegment {
    VEC3 start;                     /* 0x00 */
    VEC3 end;                       /* 0x0C */
    VEC3 delta;                     /* 0x18 */
} LineSegment;

typedef struct Moby {
    char pad_00[0x48];
    char *mixer;                    /* 0x48 */
} Moby;

typedef struct PadInput {
    char pad_00[0x18];
    unsigned int buttons;           /* 0x18 */
    float stickX;                   /* 0x1C */
    float stickY;                   /* 0x20 */
} PadInput;

typedef struct RATCHET {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x80 - 0x3C];
    PadInput pad;                   /* 0x80 */
    char pad_A4[0xB0 - 0xA4];
    float field_B0;                 /* 0xB0 */
    char pad_B4[0xF8 - 0xB4];
    VEC4 rotation;                  /* 0xF8 */
    VEC4 targetRotation;            /* 0x108 */
    char pad_118[0x1EC - 0x118];
    VEC3 up;                        /* 0x1EC */
    char pad_1F8[0x260 - 0x1F8];
    Moby *moby;                     /* 0x260 */
    char pad_264[0xAB6 - 0x264];
    unsigned short nextState;       /* 0xAB6 */
    char pad_AB8[2];
    unsigned short substate;        /* 0xABA */
    char pad_ABC[0xACC - 0xABC];
    float field_ACC;                /* 0xACC */
    char pad_AD0[0xAE4 - 0xAD0];
    float field_AE4;                /* 0xAE4 */
    char pad_AE8[0xB08 - 0xAE8];
    int jumpPhase;                  /* 0xB08 */
    char pad_B0C[0xC40 - 0xB0C];
    VEC4 startRotation;             /* 0xC40 */
    VEC4 wallDir;                   /* 0xC50 */
    char pad_C60[0x10];
    VEC4 sideDir;                   /* 0xC70 */
    unsigned int nextSubstate;      /* 0xC80 */
    float startHeight;              /* 0xC84 */
    float endHeight;                /* 0xC88 */
    float duration;                 /* 0xC8C */
    float time;                     /* 0xC90 */
    char pad_C94[4];
    float pullSpeed;                /* 0xC98 */
    char pad_C9C[4];
    float slideSpeed;               /* 0xCA0 */
    float slideTarget;              /* 0xCA4 */
    float slideAccel;               /* 0xCA8 */
    float accel;                    /* 0xCAC */
    float decel;                    /* 0xCB0 */
    float maxSpeed;                 /* 0xCB4 */
} RATCHET;

extern VEC3 G_DownVector;
extern float D_L03_00302A44;
extern float g_plr_coll_sphr_y_ofs;
extern float g_plr_coll_sphr_rad;
extern float g_plr_coll_sphr_jump_rad_mod;

extern float sqrtf(float x);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int ANIM_IsBlending__FPC10ANIM_Mixer(char *mixer);
extern int LEDGEGRAB_CheckPadActions__FP7RATCHETUi(RATCHET *self, unsigned int buttons);
extern void LEDGEGRAB_CalcLedgeEndPos__FP7RATCHETbP4VEC4(RATCHET *self, int left, VEC4 *out);
extern void LEDGEGRAB_CalcLedgeSidePos__FP7RATCHETbP4VEC3T2(RATCHET *self, int left, VEC3 *start, VEC3 *end);
extern void LEDGEGRAB_UpdateControlsNormal_Analog__FP7RATCHET(RATCHET *self);
extern void DEBUGDRAW_DrawRay__FPC4VEC3T0fUi(const VEC3 *start, const VEC3 *dir, float length, unsigned int color);
extern void DEBUGDRAW_DrawLineSegment__FPC11LineSegmentUib(const LineSegment *segment, unsigned int color, int arrow);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *dist, CollSurfaceInfo *info, const VEC3 *start, float endY, int mask, int flags);
extern int MOBYCOLL_FindFirstIntersectingTri__FRC11LineSegmentPfP15CollSurfaceInfo(const LineSegment *segment, float *t, CollSurfaceInfo *info);
extern float MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(VEC3 *out, CollSurfaceInfo *info, const VEC3 *center, float radius, int mask, int a, int b, unsigned int c, int d);
extern void RATCHET_JumpApplyGrav__FP7RATCHETf(RATCHET *self, float gravity);
extern void RATCHET_JumpSetPhase__FP7RATCHET(RATCHET *self);
extern void RATCHET_CollisionSphere__FP7RATCHETfffii(RATCHET *self, float yOffset, float radius, float jumpRadius, int mask, int flags);
extern void PLAYER_UpdateMovement__FP6PLAYER(RATCHET *self);
extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void SetLength(VEC3 *out, const VEC3 *in, float length)
{
    float k = length / Length(in);

    Scale(out, in, k);
}

static __inline__ void AddScaled(VEC3 *pos, const VEC3 *dir, float k)
{
    VEC3 step;

    Scale(&step, dir, k);
    Add(pos, pos, &step);
}

static __inline__ void SetSideAndHeight(VEC3 *out, float side, float height)
{
    out->x = out->z = side;
    out->y = height;
}

static __inline__ void SetVertical(LineSegment *segment, float height)
{
    float side = 0.0f;

    Copy(&segment->end, &segment->start);
    segment->end.y += height;
    SetSideAndHeight(&segment->delta, side, height);
}

void LEDGEGRAB_UpdateSubstates__FP7RATCHET(RATCHET *self)
{
    PadInput *pad = &self->pad;
    float x;

    self->slideTarget = 0.0f;
    switch (self->substate) {
    case 1: {
        VEC4 *rotation;
        float t;

        if (self->time < self->duration)
            AddScaled(&self->pos, (VEC3 *)&self->wallDir, self->pullSpeed);
        self->time += 1.0f;
        t = self->time / self->duration;
        if (t > 1.0f)
            t = 1.0f;
        self->pos.y = Lerp(self->startHeight, self->endHeight, t);
        rotation = &self->rotation;
        rotation->x = Lerp(self->startRotation.x, self->wallDir.x, t);
        rotation->y = Lerp(self->startRotation.y, self->wallDir.y, t);
        rotation->z = Lerp(self->startRotation.z, self->wallDir.z, t);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->pos.y = self->endHeight;
            self->nextSubstate = 2;
            Copy4(&self->targetRotation, rotation);
        }
        if (t < 1.0f)
            break;
    }
    case 2:
        if (LEDGEGRAB_CheckPadActions__FP7RATCHETUi(self, pad->buttons))
            break;
        x = pad->stickX;
        if (!(__builtin_fabsf(pad->stickY) > 0.9f)) {
            if (x < 0.0f)
                self->nextSubstate = 3;
            else if (x > 0.0f)
                self->nextSubstate = 4;
            if (self->nextSubstate != 2) {
                VEC4 end;
                CollSurfaceInfo info;
                float dist;

                LEDGEGRAB_CalcLedgeEndPos__FP7RATCHETbP4VEC4(self, x < 0.0f, &end);
                DEBUGDRAW_DrawRay__FPC4VEC3T0fUi((VEC3 *)&end, &G_DownVector, 0.15f, 0xFFFFFFFF);
                if (!(unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&dist, &info, (VEC3 *)&end, end.y - D_L03_00302A44, 0x78, 0) || dist > 0.15f)
                    self->nextSubstate = 2;
            }
        }
        break;
    case 3:
    case 4:
        if (LEDGEGRAB_CheckPadActions__FP7RATCHETUi(self, pad->buttons))
            break;
        x = pad->stickX;
        if (__builtin_fabsf(pad->stickY) > 0.9f) {
            self->nextSubstate = 2;
        } else {
            if ((self->substate == 3 && x >= 0.0f) || (self->substate == 4 && x <= 0.0f)) {
                self->nextSubstate = 2;
            } else {
                VEC4 end;
                CollSurfaceInfo info;
                LineSegment segment;
                float dist;
                float t;
                float animTime;

                LEDGEGRAB_CalcLedgeEndPos__FP7RATCHETbP4VEC4(self, self->substate == 3, &end);
                if (!(unsigned char)MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&dist, &info, (VEC3 *)&end, end.y - D_L03_00302A44, 0x78, 0) || dist > 0.15f) {
                    self->nextSubstate = 2;
                    break;
                }
                Copy(&segment.start, (VEC3 *)&end);
                SetVertical(&segment, 2.0f);
                if (MOBYCOLL_FindFirstIntersectingTri__FRC11LineSegmentPfP15CollSurfaceInfo(&segment, &t, 0)) {
                    self->nextSubstate = 2;
                    break;
                }
                LEDGEGRAB_CalcLedgeSidePos__FP7RATCHETbP4VEC3T2(self, self->substate == 3, &segment.start, &segment.end);
                Sub(&segment.delta, &segment.end, &segment.start);
                DEBUGDRAW_DrawLineSegment__FPC11LineSegmentUib(&segment, 0xFFFF0000, 0);
                if (MOBYCOLL_FindFirstIntersectingTri__FRC11LineSegmentPfP15CollSurfaceInfo(&segment, &t, 0)) {
                    VEC3 push;
                    float length;

                    Sub(&push, &segment.start, &segment.end);
                    length = Length(&push);
                    SetLength(&push, &push, length - length * t);
                    Add(&self->pos, &self->pos, &push);
                }
                animTime = MOBY_GetMobyAnimTime__FPC4Moby(self->moby);
                if (animTime > 0.2f && animTime < 0.3f) {
                    if (self->substate == 3)
                        self->slideTarget = -0.03f;
                    else
                        self->slideTarget = 0.03f;
                }
            }
        }
        break;
    case 5:
        if (!ANIM_IsBlending__FPC10ANIM_Mixer(self->moby->mixer) && MOBY_GetMobyAnimTime__FPC4Moby(self->moby) > 1.0f / 15.0f)
            self->nextSubstate = 6;
        break;
    case 6:
        RATCHET_JumpApplyGrav__FP7RATCHETf(self, self->field_ACC + self->field_AE4);
        RATCHET_JumpSetPhase__FP7RATCHET(self);
        LEDGEGRAB_UpdateControlsNormal_Analog__FP7RATCHET(self);
        PLAYER_UpdateMovement__FP6PLAYER(self);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1) || self->jumpPhase == 2)
            self->nextState = 4;
        RATCHET_CollisionSphere__FP7RATCHETfffii(self, g_plr_coll_sphr_y_ofs, g_plr_coll_sphr_rad, g_plr_coll_sphr_jump_rad_mod, 0x68, 0);
        return;
    }

    {
        VEC4 center;
        VEC3 raise;
        VEC3 back;
        VEC3 hit;
        CollSurfaceInfo info;
        VEC3 move;
        float dist;

        Copy((VEC3 *)&center, &self->pos);
        Scale(&raise, &self->up, 0.75f);
        Add((VEC3 *)&center, (VEC3 *)&center, &raise);
        center.w = 0.6f;
        Scale(&back, &self->forward, -0.1f);
        Add((VEC3 *)&center, (VEC3 *)&center, &back);
        dist = MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(&hit, &info, (VEC3 *)&center, center.w, 0x68, 0, 0, 0, 1);
        if (__builtin_fabsf(dist - center.w) > 0.0001f && info.type == 2) {
            self->jumpPhase = 2;
            self->nextState = 4;
            self->field_B0 = 0.0f;
        }
        GU_AccelDescel__FPffT0fff(&self->slideSpeed, self->slideTarget, &self->slideAccel, self->accel, self->decel, self->maxSpeed);
        Scale(&move, (VEC3 *)&self->sideDir, self->slideSpeed);
        Add(&self->pos, &self->pos, &move);
    }
}
