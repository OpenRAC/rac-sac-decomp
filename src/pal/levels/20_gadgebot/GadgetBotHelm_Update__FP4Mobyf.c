/* GadgetBotHelm_Update__FP4Mobyf -- 3168 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame update of a gadgebot helm. It tumbles as a physics body until it
 * rests, then sparks on the ground and waits for a head; once called it flies
 * along a curve onto the head, and when three helms are in place a message shows.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX3 {
    float m[3][4];                  /* 0x00 */
} MATRIX3;

typedef struct MATRIX4 {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 forward;                   /* 0x10 */
    float pad_1C;
    VEC3 up;                        /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
} MATRIX4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    void *state;                    /* 0x58 */
    char pad_5C[0x10];
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
} Moby;

typedef struct BALLPHYSICS_Config {
    float unk_00;                   /* 0x00 */
    float spinDamping;              /* 0x04 */
    char pad_08[0x38];
    int collideMask;                /* 0x40 */
    int ignoreMask;                 /* 0x44 */
} BALLPHYSICS_Config;

typedef struct BALLPHYSICS_Body {
    unsigned char flags;            /* 0x00, bit 2: at rest */
    char pad_01[0xF];
    VEC3 spinAxis;                  /* 0x10 */
    float spinSin;                  /* 0x1C */
    float spinCos;                  /* 0x20 */
    char pad_24[0x14];
} BALLPHYSICS_Body;

typedef struct HelmState {
    char pad_00[0xC];
    unsigned short gridFlags;       /* 0x0C, bit 3: skipped by collision tests */
    char pad_0E[0xA];
    BALLPHYSICS_Body body;          /* 0x18 */
    const MATRIX4 *headMat;         /* 0x50 */
    VEC3 startPos;                  /* 0x54 */
    VEC3 startUp;                   /* 0x60 */
    VEC3 endPos;                    /* 0x6C */
    VEC3 endUp;                     /* 0x78 */
    MATRIX4 localMat;               /* 0x84 */
    Moby *ground;                   /* 0xC4 */
} HelmState;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct SPARK_WedgeEmitter {
    VEC3 direction;                 /* 0x00 */
    VEC3 right;                     /* 0x0C */
    VEC3 up;                        /* 0x18 */
    VEC3 pos;                       /* 0x24 */
    float unk_30;
    float unk_34;
    float unk_38;
    float unk_3C;
    float floorY;                   /* 0x40 */
    float unk_44;
    const void *config;             /* 0x48 */
} SPARK_WedgeEmitter;

extern char D_L20_0033ABB8[];
extern BALLPHYSICS_Config D_L20_00206A08;
extern float D_L20_00206A00;
extern unsigned char D_L20_002069FC;
extern char D_L20_0033AA20[];
extern char D_L20_0023E0C8[];
extern const char D_L20_0023C6E0[];    /* "ht_foundrybots_severed_head" */
extern int D_L20_002069F8;
extern unsigned int D_L20_00206A04;
extern unsigned char D_L20_002AA12D;

extern float sqrtf(float x);
extern int rand(void);
extern Moby *GadgetBot_GetPlayer__Fv(void);
extern void GadgetBot_DisableCollision__FP4Moby(Moby *moby);
extern void GadgetBot_EnableCollision__FP4Moby(Moby *moby);
extern void BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(
    BALLPHYSICS_Body *body, void *dispatcher, VEC3 *pos, CollSurfaceInfo *info,
    const BALLPHYSICS_Config *config, float maxStep, float rate);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *m);
extern void VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX3 *m);
extern void MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(MATRIX3 *out, const MATRIX3 *m, int op, float x, float y, float z, float s, float c);
extern void GadgetBotHelm_Moved__FP4Moby(Moby *self);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, CollSurfaceInfo *info, const VEC3 *pos, float radius, int collideMask, int ignoreMask);
extern void VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *m);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int GLOBALVARS_CanGoToLevel__FUi(unsigned int level);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const void *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void EmitParticles__FiPC18SPARK_WedgeEmitteriff(int system, const SPARK_WedgeEmitter *emitter, int count, float age, float step);
extern void GadgetBotHelm_SetHeadMat__FP4MobyPC7MATRIX4(Moby *self, const MATRIX4 *head);
extern float VEC_AngleBetweenVectors__FPC4VEC3T0b(const VEC3 *a, const VEC3 *b, int normalized);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *m, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *m, const MATRIX3 *rotation);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);

/* Shows a help line even if it was shown before. */
#define SHOW_HELP_AGAIN(text, id) \
    do { \
        HUDHELP_ForgetHelpWasShown__Fi(id); \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
    } while (0)

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}


static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(length2 < 9.5367432e-07f)) {
        float scale = 1.0f / sqrtf(length2);

        v->x = v->x * scale;
        v->y = v->y * scale;
        v->z = v->z * scale;
    }
}

static __inline__ float RandomFrom(float min, float range)
{
    return rand() * 4.656613e-10f * range + min;
}

/* Eases from one value to another as t goes from 0 to 1. */
static __inline__ float SmoothStep(const float *from, const float *to, float t)
{
    float t2;

    if (t <= 0.0001f)
        return *from;
    if (t >= 0.999f)
        return *to;
    t2 = t * t;
    return (*to - *from) * (t2 * -2.0f * t + t2 * 3.0f) + *from;
}

static __inline__ void SmoothStepVec(VEC3 *out, const VEC3 *from, const VEC3 *to, float t)
{
    out->x = SmoothStep(&from->x, &to->x, t);
    out->y = SmoothStep(&from->y, &to->y, t);
    out->z = SmoothStep(&from->z, &to->z, t);
}

/* Point at t on the quadratic curve from a to c with control point b. */
static __inline__ void CurvePoint(VEC3 *out, const VEC3 *a, const VEC3 *b, const VEC3 *c, float t)
{
    float s = 1.0f - t;
    float wa = s * s;
    float wb = s * (2.0f * t);
    float wc = t * t;

    out->x = a->x * wa + b->x * wb + c->x * wc;
    out->y = a->y * wa + b->y * wb + c->y * wc;
    out->z = a->z * wa + b->z * wb + c->z * wc;
}

/* Brings the spin of a resting body toward none. */
static __inline__ void DampSpin(float *sine, float *cosine, float damping)
{
    float c = *cosine * damping + (1.0f - damping);
    float s = *sine * damping;
    float scale = 1.0f / sqrtf(c * c + s * s);

    *cosine = c * scale;
    *sine = s * scale;
}

static __inline__ void StepBody(BALLPHYSICS_Body *body, void *dispatcher, VEC3 *pos,
                                CollSurfaceInfo *info, const BALLPHYSICS_Config *config)
{
    if (body->flags & 4)
        DampSpin(&body->spinSin, &body->spinCos, config->spinDamping);
    else
        BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(
            body, dispatcher, pos, info, config, 0.2f, 60.0f);
}

static __inline__ void RotateAxis(MATRIX3 *out, const MATRIX3 *m, const VEC3 *axis, float s, float c)
{
    MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(out, m, 0, axis->x, axis->y, axis->z, s, c);
}

/* Turns a matrix by the spin of a body. */
static __inline__ void RotateBySpin(MATRIX3 *out, const MATRIX3 *m, const BALLPHYSICS_Body *body)
{
    RotateAxis(out, m, &body->spinAxis, body->spinSin, body->spinCos);
}

void GadgetBotHelm_Update__FP4Mobyf(Moby *self, float dt)
{
    HelmState *state = self->state;

    if (self->mode == 0) {
        GadgetBot_DisableCollision__FP4Moby(GadgetBot_GetPlayer__Fv());
        {
            CollSurfaceInfo info;
            MATRIX3 rotation;

            state->gridFlags |= 8;
            StepBody(&state->body, D_L20_0033ABB8, &self->matrix.pos, &info, &D_L20_00206A08);
            state->gridFlags &= ~8;
            GadgetBot_EnableCollision__FP4Moby(GadgetBot_GetPlayer__Fv());

            VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&rotation, &self->matrix);
            RotateBySpin(&rotation, &rotation, &state->body);
            VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(&self->matrix, &rotation);
            GadgetBotHelm_Moved__FP4Moby(self);

            if (state->body.flags & 4) {
                MATRIX4 inverse;
                float distance;

                state->gridFlags |= 8;
                distance = 1000.0f;
                if (MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
                        &distance, &info, &self->matrix.pos, 0.5f,
                        D_L20_00206A08.collideMask, D_L20_00206A08.ignoreMask)
                    && info.kind == 2 && info.moby->type->id != 0xA75103E8) {
                    Moby *ground = info.moby;

                    VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&inverse, &ground->matrix);
                    VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&state->localMat, &self->matrix, &inverse);
                    state->ground = ground;
                } else {
                    state->ground = 0;
                }
                state->gridFlags &= ~8;
                self->mode = 1;
            }
        }
        if (self->matrix.pos.y <= -10.0f) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    } else if (self->mode == 1) {
        D_L20_00206A00 += 1.0f / 25.0f;
        if (!D_L20_002069FC && !GLOBALVARS_CanGoToLevel__FUi(21) && D_L20_00206A00 >= 30.0f) {
            SHOW_HELP_AGAIN(D_L20_0023C6E0, -0x6F);
            D_L20_00206A00 = 0.0f;
        }
        if (state->ground != 0)
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&self->matrix, &state->localMat, &state->ground->matrix);

        self->timer -= 1.0f / 25.0f;
        if (self->timer <= 0.0f) {
            SPARK_WedgeEmitter emitter;

            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(D_L20_0033AA20, &self->matrix.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            emitter.config = D_L20_0023E0C8;
            Negate(&emitter.direction, &self->matrix.forward);
            Copy(&emitter.right, &self->matrix.right);
            Copy(&emitter.up, &self->matrix.up);
            emitter.unk_38 = 0.25f;
            emitter.unk_3C = 0.25f;
            emitter.unk_30 = 0.05f;
            emitter.unk_34 = 0.1f;
            emitter.unk_44 = 1.0f;
            emitter.floorY = self->matrix.pos.y - 0.2f;
            AddScaled(&emitter.pos, &self->matrix.pos, &self->matrix.forward, -0.1f);
            EmitParticles__FiPC18SPARK_WedgeEmitteriff(D_L20_002069F8, &emitter, 10, 0.0f, 0.0f);

            Negate(&emitter.direction, &emitter.direction);
            Negate(&emitter.right, &emitter.right);
            Negate(&emitter.up, &emitter.up);
            AddScaled(&emitter.pos, &self->matrix.pos, &self->matrix.forward, 0.1f);
            EmitParticles__FiPC18SPARK_WedgeEmitteriff(D_L20_002069F8, &emitter, 10, 0.0f, 0.0f);
            self->timer = RandomFrom(0.5f, 1.5f);
        }
    } else if (self->mode == 2) {
        VEC3 axis;
        MATRIX3 rotation;
        VEC3 middle;
        float angle;

        GadgetBotHelm_SetHeadMat__FP4MobyPC7MATRIX4(self, state->headMat);
        self->timer += 1.0f / (0.4f * 25.0f);
        if (self->timer > 1.0f)
            self->timer = 1.0f;

        SmoothStepVec(&self->matrix.up, &state->startUp, &state->endUp, self->timer);
        Normalize(&self->matrix.up);
        Cross(&self->matrix.right, &self->matrix.forward, &self->matrix.up);
        Normalize(&self->matrix.right);
        Cross(&self->matrix.forward, &self->matrix.up, &self->matrix.right);

        angle = VEC_AngleBetweenVectors__FPC4VEC3T0b(&self->matrix.forward, &state->headMat->forward, 1);
        Cross(&axis, &self->matrix.forward, &state->headMat->forward);
        Normalize(&axis);
        VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, &axis, angle * self->timer);
        VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);

        Sub(&middle, &state->endPos, &state->startPos);
        AddScaled(&middle, &state->startPos, &middle, 0.5f);
        AddScaled(&middle, &middle, &state->headMat->forward, 1.5f);
        CurvePoint(&self->matrix.pos, &state->startPos, &middle, &state->endPos, self->timer);

        self->color = MU_LerpColor__FUiUif(0, 0xFF00FF00, self->timer);
        if (self->timer >= 1.0f)
            self->mode = 3;
    } else if (self->mode == 3) {
        D_L20_00206A04++;
        if (D_L20_00206A04 >= 3 && !GLOBAL_GetFlagBit__FUiUc(0x1D, 2)) {
            HUD_oneLiner__FPCcUi(0, 0x765);
            GLOBAL_SetFlagBit__FUiUcUc(0x1D, 0xFF, 2);
            D_L20_002AA12D = 0x40;
        }
    }
}
