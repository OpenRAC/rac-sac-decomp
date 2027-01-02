/* DamPowerup_Update__FP4Mobyf -- 2060 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Drops the powerup crate after a delay, lets it bounce and settle on the
 * ground, and starts its effect once it is collected. Also runs the wobble
 * spring and the two spinning angles used for drawing.
 * The retail code also stores three results that go unused, and they are kept
 * here: the landing direction is never read, the trigger matrices are set to
 * identity and then overwritten, and each angle is stored before it is wrapped.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;
typedef struct { float m00, m01, m10, m11; } MATRIX2;
typedef struct { float s, c; } SinCos;
typedef struct { unsigned int id; } SoundHandle;
struct DRAW_RenderContext;

typedef struct Trigger {
    int unk_00;
    MATRIX4 matrix;                         /* 0x04 */
    MATRIX4 inverse;                        /* 0x44 */
    int owner;                              /* 0x84 */
    unsigned char shape;                    /* 0x88 */
    char pad_89[3];
} Trigger;

typedef struct PowerupState {
    char pad_00[0x18];
    Trigger trigger;                        /* 0x18 */
    SinCos spin[2];                         /* 0xA4 */
    float angle[2];                         /* 0xB4 */
    float angleSpeed[2];                    /* 0xBC */
    VEC3 velocity;                          /* 0xC4 */
    VEC3 direction;                         /* 0xD0 */
    char pad_DC[4];
    float groundHeight;                     /* 0xE0 */
    char pad_E4[4];
    float wobble;                           /* 0xE8 */
    MATRIX2 spring;                         /* 0xEC */
    float wobbleSpeed;                      /* 0xFC */
    float scale;                            /* 0x100 */
    unsigned char unk_104;
    unsigned char kind;                     /* 0x105 */
} PowerupState;

typedef struct PowerupParams {
    int unk_00;
    float delay;                            /* 0x04 */
} PowerupParams;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00, row 3 is the position */
    void *type;                             /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    int unk_5C;
    char pad_60[4];
    unsigned int flags;                     /* 0x64 */
    char pad_68[8];
    float timer;                            /* 0x70 */
} Moby;

typedef struct DUST_SphereEmitter {
    VEC3 center;                            /* 0x00 */
    float radius0, radius1;                 /* 0x0C */
    float cosine0, cosine1;                 /* 0x14 */
    const void *config;                     /* 0x1C */
} DUST_SphereEmitter;

extern const SoundHandle D_L27_00341028;
extern const VEC3 G_UpVector;
extern const MATRIX4 g_identityMatrix;
extern int D_L27_0020BA58;
extern char D_L27_0020BA70[];

extern float sqrtf(float x);
extern float floorf(float x);
extern float cosf(float x);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void DamPowerup_CreateImpulse__FP4MobyPC4VEC3bf(Moby *self, const VEC3 *direction, int mode, float scale);
extern Moby *DamController_GetLawnmowerAvoids__Fv(void);
extern int VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *in);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void EmitParticles__FiPC18DUST_SphereEmitteriff(int system, const DUST_SphereEmitter *e, int wanted, float age, float step);
extern void DamPlane_RequestFlyby__Fv(void);
extern void DamPill_SpawnGroup__FbPC4VEC3(int big, const VEC3 *pos);
extern void DamLawnmower_Activate__FP7MATRIX4(MATRIX4 *m);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void DamPowerup_Draw__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context, void *arg);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(void (*draw)(const struct DRAW_RenderContext *, void *), void *arg, unsigned int order);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void VEC_AddTo(VEC3 *v, const VEC3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static __inline__ float VEC_Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void VEC_Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void VEC_Normalize(VEC3 *out, const VEC3 *v)
{
    float inv = 1.0f / VEC_Length(v);

    VEC_Scale(out, v, inv);
}

static __inline__ void CopyRow(VEC4 *d, const VEC4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void CopyMatrix(MATRIX4 *d, const MATRIX4 *s)
{
    d->row[2].x = s->row[2].x;
    d->row[2].y = s->row[2].y;
    d->row[2].z = s->row[2].z;
    d->row[2].w = s->row[2].w;
    d->row[0].x = s->row[0].x;
    d->row[0].y = s->row[0].y;
    d->row[0].z = s->row[0].z;
    d->row[0].w = s->row[0].w;
    d->row[1].x = s->row[1].x;
    d->row[1].y = s->row[1].y;
    d->row[1].z = s->row[1].z;
    d->row[1].w = s->row[1].w;
    d->row[3].x = s->row[3].x;
    d->row[3].y = s->row[3].y;
    d->row[3].z = s->row[3].z;
    d->row[3].w = s->row[3].w;
}

static __inline__ void Trigger_SetMatrix(Trigger *t, const MATRIX4 *m)
{
    VEC3 size = { 1.0f, 1.0f, 1.0f };

    size.x += size.x;
    size.y += size.y;
    size.z += size.z;
    VEC_Scale((VEC3 *)&t->matrix.row[0], (const VEC3 *)&m->row[0], size.x);
    VEC_Scale((VEC3 *)&t->matrix.row[1], (const VEC3 *)&m->row[1], size.y);
    VEC_Scale((VEC3 *)&t->matrix.row[2], (const VEC3 *)&m->row[2], size.z);
    CopyRow(&t->matrix.row[3], &m->row[3]);
    VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&t->inverse, &t->matrix);
}

static __inline__ void Trigger_InitBox(Trigger *t, const Moby *moby)
{
    t->shape = 2;
    t->owner = moby->unk_5C;
    CopyMatrix(&t->matrix, &g_identityMatrix);
    CopyMatrix(&t->inverse, &g_identityMatrix);
    Trigger_SetMatrix(t, &moby->matrix);
}

static __inline__ void TriggerCollection_Add(Moby *collection, Trigger *t)
{
    Trigger **slot = (Trigger **)collection->params + collection->mode;

    *slot = t;
    collection->mode++;
}

static __inline__ void Spring_Step(float *x, float *v, const MATRIX2 *m)
{
    float a = m->m00;
    float b = m->m01;
    float c = m->m10;
    float d = m->m11;
    float newX = a * *x + b * *v;
    float newV = c * *x + d * *v;

    *v = newV;
    *x = newX;
}

static __inline__ void GetSinCos(float angle, float *outSin, float *outCos)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    *outSin = s;
    *outCos = c;
}

void DamPowerup_Update__FP4Mobyf(Moby *self, float dt)
{
    PowerupState *state = self->state;
    PowerupParams *params = self->params;
    unsigned int i;

    if (self->mode == 0) {
        self->timer += 1.0f / 25.0f;
        if (self->timer >= params->delay) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L27_00341028, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            self->mode = 1;
        }
    } else if (self->mode == 1) {
        state->velocity.y += -15.8f * (1.0f / 25.0f) * (1.0f / 25.0f);
        VEC_AddTo((VEC3 *)&self->matrix.row[3], &state->velocity);
        if (self->matrix.row[3].y <= state->groundHeight) {
            VEC3 direction;
            Moby *avoids;

            VEC_Normalize(&direction, &state->velocity);
            self->mode = 2;
            DamPowerup_CreateImpulse__FP4MobyPC4VEC3bf(self, &G_UpVector, 1, 1.0f);
            self->matrix.row[3].y = state->groundHeight;
            state->velocity.y = -state->velocity.y * 0.5f;
            self->timer = 1.0f;
            avoids = DamController_GetLawnmowerAvoids__Fv();
            Trigger_InitBox(&state->trigger, self);
            TriggerCollection_Add(avoids, &state->trigger);
            if (state->kind == 2) {
                HUDHELP_showHelp__FPCciUibT3(0, -0x8C, 0xFFFFFFFF, 1, 0);
            } else if (state->kind == 1) {
                HUDHELP_showHelp__FPCciUibT3(0, -0x8D, 0xFFFFFFFF, 1, 0);
            } else if (state->kind == 0) {
                HUDHELP_showHelp__FPCciUibT3(0, -0x8B, 0xFFFFFFFF, 1, 0);
            }
        }
    } else if (self->mode == 2) {
        state->velocity.y += -15.8f * (1.0f / 25.0f) * (1.0f / 25.0f);
        self->matrix.row[3].y += state->velocity.y;
        if (self->matrix.row[3].y <= state->groundHeight) {
            float strength;

            self->matrix.row[3].y = state->groundHeight;
            state->velocity.y = -state->velocity.y * 0.5f;
            strength = self->timer * 0.5f;
            if (strength * 20.0f > state->wobbleSpeed) {
                self->timer = strength;
                DamPowerup_CreateImpulse__FP4MobyPC4VEC3bf(self, &G_UpVector, 0, strength);
            }
        }
    } else if (self->mode == 3) {
        if (self->phase == 0) {
            state->scale *= 1.5f;
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 0.1f) {
                DUST_SphereEmitter dust;

                self->timer = 0.0f;
                self->phase = 1;
                VEC_Copy(&dust.center, (VEC3 *)&self->matrix.row[3]);
                dust.center.y += 2.0f;
                dust.radius0 = 2.0f;
                dust.radius1 = 3.0f;
                dust.cosine1 = -1.0f;
                dust.cosine0 = 1.0f;
                dust.config = D_L27_0020BA70;
                EmitParticles__FiPC18DUST_SphereEmitteriff(D_L27_0020BA58, &dust, 50, self->timer, self->timer);
                if (state->kind == 0) {
                    DamPlane_RequestFlyby__Fv();
                } else if (state->kind == 2) {
                    DamPill_SpawnGroup__FbPC4VEC3(0, (VEC3 *)&self->matrix.row[3]);
                } else if (state->kind == 1) {
                    DamLawnmower_Activate__FP7MATRIX4(&self->matrix);
                } else if (state->kind == 3) {
                    DamPill_SpawnGroup__FbPC4VEC3(1, (VEC3 *)&self->matrix.row[3]);
                }
                MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
                return;
            }
        }
    }

    Spring_Step(&state->wobble, &state->wobbleSpeed, &state->spring);
    if (!(self->flags & 0x20)) {
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(DamPowerup_Draw__FPC18DRAW_RenderContextPv, self, 0);
    }
    for (i = 0; i < 2; i++) {
        float angle = state->angle[i];

        angle += state->angleSpeed[i] * (1.0f / 25.0f);
        state->angle[i] = angle;
        angle -= floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
        state->angle[i] = angle;
        GetSinCos(angle, &state->spin[i].s, &state->spin[i].c);
    }
}
