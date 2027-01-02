/* GBElectrode_Update__FP4Mobyf -- 1480 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Charges the electrode while an energy beam touches it. Once it is full and its
 * widget is gone, it sinks into the ground and sends sparks along its curve.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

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

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    void *type;                     /* 0x40 */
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
    float charge;                   /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

typedef struct Curve {
    char pad_00[4];
    VEC3 *points;                   /* 0x04 */
} Curve;

typedef struct ElectrodeParams {
    Moby *widget;                   /* 0x00 */
    Curve *curve;                   /* 0x04 */
} ElectrodeParams;

typedef struct ElectrodeState {
    int powered;                    /* 0x00 */
    char pad_04[8];
    VEC3 sparkPos;                  /* 0x0C */
    int unk_18;                     /* 0x18 */
    unsigned int sound;             /* 0x1C */
    unsigned char segment;          /* 0x20 */
} ElectrodeState;

typedef struct SPARK_WedgeEmitter {
    VEC3 axisX;                     /* 0x00 */
    VEC3 axisY;                     /* 0x0C */
    VEC3 axisZ;                     /* 0x18 */
    VEC3 position;                  /* 0x24 */
    float minSpeed;                 /* 0x30 */
    float maxSpeed;                 /* 0x34 */
    float angleX;                   /* 0x38 */
    float angleY;                   /* 0x3C */
    float floorHeight;              /* 0x40 */
    float scale;                    /* 0x44 */
    const void *effect;             /* 0x48 */
} SPARK_WedgeEmitter;

struct DRAW_RenderContext;

extern unsigned int g_frameCount;
extern unsigned int G_invalidSoundHandle;
extern int D_L28_00204E00;
extern char D_L28_0023C5C8[];
extern char D_L28_0023C5F0[];

extern int GadgetBotWidgetShared_IsActive__FP4Moby(Moby *widget);
extern int GBEnergy_TestCircle__FPC4VEC2f(const VEC2 *center, float radius);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern unsigned int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
    unsigned int bank, unsigned int id, const VEC3 *pos, float volume, float pitch, int flag,
    float f2, float f3, float f4);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stopFlag);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern void EmitParticles__FiPC18SPARK_WedgeEmitteriff(int system, const SPARK_WedgeEmitter *emitter,
                                                      int count, float f0, float f1);
extern void GBElectrode_DrawElectricity__FPC18DRAW_RenderContextPv(
    const struct DRAW_RenderContext *context, void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
    void (*callback)(const struct DRAW_RenderContext *, void *), void *data, unsigned int key);
extern const MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern int GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(VEC3 *point, const Curve *curve,
                                                      unsigned char *segment, float distance,
                                                      int flag, VEC3 *direction, float *t,
                                                      int loop);

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void SetVec3(VEC3 *dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

/* Cubic ease between two values. */
static __inline__ float SmoothStep(float from, float to, float t)
{
    if (t <= 0.0001f)
        return from;
    if (t >= 0.999f)
        return to;
    return (to - from) * (t * t * -2.0f * t + t * t * 3.0f) + from;
}

static __inline__ int IsTouched(const VEC3 *pos)
{
    VEC2 center;

    center.x = pos->x;
    center.y = pos->z;
    return GBEnergy_TestCircle__FPC4VEC2f(&center, 0.3f);
}

void GBElectrode_Update__FP4Mobyf(Moby *self, float dt)
{
    ElectrodeParams *params = self->params;
    ElectrodeState *state = self->state;

    if (self->mode == 0) {
        Moby *widget = params->widget;

        if (widget != 0 && !(widget->flags & 1) && GadgetBotWidgetShared_IsActive__FP4Moby(widget))
            params->widget = 0;

        if (IsTouched(&self->matrix.pos)) {
            if (!SOUND_IsHandleValid__FUi(state->sound))
                state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
                    0x6DBE0EA3, 0xF5557890, &self->matrix.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            self->charge += 1.0f / (0.375f * 25.0f);
            if (self->charge >= 1.0f) {
                if (widget == 0) {
                    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x659AC301, &self->matrix.pos,
                                                                  1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                    self->mode = 1;
                    self->color = 0xFFFFFFFF;
                    self->charge = 0.0f;
                    state->powered = 1;
                    return;
                }
                self->charge = 1.0f;
                state->powered = 1;
            } else {
                state->powered = 0;
            }
            if ((g_frameCount & 0x3F) == 0) {
                SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xE52836AF, &self->matrix.pos,
                                                              1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                {
                    SPARK_WedgeEmitter emitter;

                    emitter.effect = D_L28_0023C5C8;
                    CopyVec3(&emitter.axisX, (const VEC3 *)&self->matrix.row[1]);
                    CopyVec3(&emitter.axisZ, (const VEC3 *)&self->matrix.row[2]);
                    SetVec3(&emitter.axisY, -self->matrix.row[0].x, -self->matrix.row[0].y,
                            -self->matrix.row[0].z);
                    CopyVec3(&emitter.position, &self->matrix.pos);
                    emitter.position.y += 1.2f;
                    emitter.angleY = emitter.angleX = 0.5235988f;
                    emitter.minSpeed = 0.05f;
                    emitter.maxSpeed = 0.1f;
                    emitter.scale = 1.0f;
                    emitter.floorHeight = self->matrix.pos.y;
                    EmitParticles__FiPC18SPARK_WedgeEmitteriff(D_L28_00204E00, &emitter, 50, 0.0f,
                                                               0.0f);
                }
            }
        } else {
            if (SOUND_IsHandleValid__FUi(state->sound)) {
                SOUND_StopPositionalSound__FUib(state->sound, 1);
                state->sound = G_invalidSoundHandle;
            }
            state->powered = 0;
            self->charge -= 1.0f / (0.375f * 25.0f);
            if (self->charge < 0.0f)
                self->charge = 0.0f;
        }
        self->color = MU_LerpColor__FUiUif(0xFF333333, 0xFFFFFFFF, self->charge);
        if (self->charge > 0.0f)
            DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
                GBElectrode_DrawElectricity__FPC18DRAW_RenderContextPv, self, 0);
    } else if (self->mode == 1) {
        const MATRIX4 *home = LEVEL_GetBackupMobyMatrix__FPC4Moby(self);
        float top = home->pos.y;
        float bottom = top - 1.0f;

        self->charge += 1.0f / (1.5f * 25.0f);
        if (self->charge > 1.0f)
            self->charge = 1.0f;
        self->matrix.pos.y = SmoothStep(top, bottom, self->charge);
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
            GBElectrode_DrawElectricity__FPC18DRAW_RenderContextPv, self, 0);
        if (self->charge >= 1.0f) {
            if (SOUND_IsHandleValid__FUi(state->sound)) {
                SOUND_StopPositionalSound__FUib(state->sound, 1);
                state->sound = G_invalidSoundHandle;
            }
            if (params->curve != 0) {
                if (GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(&state->sparkPos, params->curve,
                                                               &state->segment, 8.0f * (1.0f / 25.0f), 1, 0, 0,
                                                               1)) {
                    state->segment = 0;
                    CopyVec3(&state->sparkPos, params->curve->points);
                }
                {
                    SPARK_WedgeEmitter emitter;

                    emitter.effect = D_L28_0023C5F0;
                    CopyVec3(&emitter.axisX, (const VEC3 *)&self->matrix.row[1]);
                    CopyVec3(&emitter.axisZ, (const VEC3 *)&self->matrix.row[2]);
                    SetVec3(&emitter.axisY, -self->matrix.row[0].x, -self->matrix.row[0].y,
                            -self->matrix.row[0].z);
                    CopyVec3(&emitter.position, &state->sparkPos);
                    emitter.angleY = emitter.angleX = 3.14f;
                    emitter.minSpeed = 0.1f;
                    emitter.maxSpeed = 0.3f;
                    emitter.scale = 1.0f;
                    emitter.floorHeight = self->matrix.pos.y;
                    EmitParticles__FiPC18SPARK_WedgeEmitteriff(D_L28_00204E00, &emitter, 5, 0.0f,
                                                               0.0f);
                }
            }
        }
    }
}
