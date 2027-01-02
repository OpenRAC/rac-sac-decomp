/* Lvl07Generator_Update__FP4Mobyf -- 3228 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Waits for an electrified gadget bot to switch the generator on, then runs its
 * electric arcs and sparks until the power time is over.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct SoundHandle {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SoundHandle;

typedef struct Electric_Config {
    char pad_00[0x14];
    float duration;                 /* 0x14 */
} Electric_Config;

typedef struct Electric_Data {
    char pad_00[0x20];
    Electric_Config *config;        /* 0x20 */
    float time;                     /* 0x24 */
    char pad_28[8];
    signed char state;              /* 0x30 */
} Electric_Data;

typedef struct GeneratorParams {
    char pad_00[4];
    float powerTime;                /* 0x04 */
} GeneratorParams;

typedef struct GeneratorState {
    char pad_00[8];
    Electric_Data *sparks[5];       /* 0x08 */
    VEC3 ends[2];                   /* 0x1C */
    char pad_34[4];
    float timeLeft;                 /* 0x38 */
    float power;                    /* 0x3C */
    unsigned char broken;           /* 0x40 */
} GeneratorState;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 forward;                   /* 0x10 */
    float pad_1C;
    VEC3 up;                        /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    GeneratorParams *params;        /* 0x54 */
    GeneratorState *state;          /* 0x58 */
    char pad_5C[0x10];
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
} Moby;

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct SPARK_WedgeEmitter {
    MATRIX3 matrix;                 /* 0x00 */
    VEC3 pos;                       /* 0x24 */
    float field_30;                 /* 0x30 */
    float field_34;                 /* 0x34 */
    float field_38;                 /* 0x38 */
    float field_3C;                 /* 0x3C */
    float floorHeight;              /* 0x40 */
    float field_44;                 /* 0x44 */
    const void *config;             /* 0x48 */
} SPARK_WedgeEmitter;

extern int D_L20_00206C70;
extern const Electric_Config D_L20_00206C78;
extern const Electric_Config D_L20_00206CC0;
extern const VEC3 D_L20_0023E4C0[2];
extern const VEC3 D_L20_0023E4D8[2];
extern const char D_L20_0023E4F0[];
extern const SoundHandle D_L20_0033AA50;
extern const SoundHandle D_L20_0033AA58;

extern int rand(void);
extern char *GetStr__Fi(int id);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void HUD_PromptShow__FiPcN21i(int a, char *text, char *b, char *c, int d);
extern Moby *GadgetBot_GetPlayer__Fv(void);
extern int GadgetBot_IsElectrified__FP4Moby(Moby *bot);
extern VEC3 *GadgetBot_GetAntennaPos__FP4Moby17GadgetBotAntennas(Moby *bot, int antenna);
extern VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern Electric_Data *Electric_GetPooledData__Fv(void);
extern void Electric_FreePooledData__FP13Electric_Data(Electric_Data *data);
extern void Electric_Update__FP13Electric_Data(Electric_Data *data);
extern void Electric_Stop__FP13Electric_Data(Electric_Data *data);
extern void Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(
    Electric_Data *data, const Electric_Config *config, const VEC3 *from, const VEC3 *to,
    const VEC3 *up);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SoundHandle *sound, const VEC3 *pos, float volume, float pitch, int a, float b, float c,
    float d);
extern void EmitParticles__FiPC18SPARK_WedgeEmitteriff(int pool, const SPARK_WedgeEmitter *emitter,
                                                      int count, float a, float b);

static __inline__ float RandomRange(float min, float max)
{
    return rand() * 4.65661287e-10f * (max - min) + min;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Lerp(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = (b->x - a->x) * t + a->x;
    out->y = (b->y - a->y) * t + a->y;
    out->z = (b->z - a->z) * t + a->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ float FlatDistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

/* World position of a point given in the moby's own axes. */
static __inline__ void GetWorldPoint(VEC3 *out, const Moby *moby, const VEC3 *local)
{
    AddScaled(out, &moby->pos, &moby->right, local->x);
    AddScaled(out, out, &moby->forward, local->y);
    AddScaled(out, out, &moby->up, local->z);
}

static __inline__ int IsFinished(const Electric_Data *data)
{
    return data->state == 3;
}

static __inline__ void FadeOut(Electric_Data *data)
{
    data->time = __builtin_fabsf(data->config->duration) + 1.0f;
}

static __inline__ void UpdateSparks(Electric_Data **sparks)
{
    unsigned int i;

    for (i = 0; i < 5; i++) {
        if (sparks[i] != 0)
            Electric_Update__FP13Electric_Data(sparks[i]);
    }
}

static __inline__ void FreeSparks(Electric_Data **sparks)
{
    unsigned int i;

    for (i = 0; i < 5; i++) {
        if (sparks[i] != 0) {
            Electric_Stop__FP13Electric_Data(sparks[i]);
            Electric_FreePooledData__FP13Electric_Data(sparks[i]);
            sparks[i] = 0;
        }
    }
}

static __inline__ void FadeOutSparks(Electric_Data **sparks)
{
    unsigned int i;

    for (i = 0; i < 5; i++) {
        if (sparks[i] != 0)
            FadeOut(sparks[i]);
    }
}

void Lvl07Generator_Update__FP4Mobyf(Moby *self, float dt)
{
    GeneratorParams *params = self->params;
    GeneratorState *state = self->state;

    if (self->mode == 0) {
        if (state->sparks[0] != 0) {
            UpdateSparks(state->sparks);
            if (IsFinished(state->sparks[0]))
                FreeSparks(state->sparks);
        }
        state->power += 1.0f / (0.3f * 25.0f);
        if (state->power > 1.0f)
            state->power = 1.0f;
        self->color = MU_LerpColor__FUiUif(0xFFFFFFFF, 0xFF222222, state->power);
        if (GadgetBot_IsElectrified__FP4Moby(GadgetBot_GetPlayer__Fv())) {
            if (FlatDistanceSquared(&self->pos, GAMETARGET_GetTargetPos__Fv()) <= 1.0f) {
                HUD_PromptShow__FiPcN21i(0, GetStr__Fi(0x7AC), 0, 0, 0);
                if (CONTROLLER_GetButtonsPressed__FUi(2) & 0x20) {
                    unsigned int i;

                    self->timer = 0.0f;
                    self->mode = 1;
                    state->timeLeft = params->powerTime;
                    self->color = 0xFFFFFFFF;
                    state->power = 0.0f;
                    for (i = 0; i < 5; i++) {
                        if (state->sparks[i] != 0) {
                            Electric_Stop__FP13Electric_Data(state->sparks[i]);
                            Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(
                                state->sparks[i], &D_L20_00206CC0,
                                GadgetBot_GetAntennaPos__FP4Moby17GadgetBotAntennas(
                                    GadgetBot_GetPlayer__Fv(), 0),
                                &self->pos, &self->forward);
                        }
                    }
                }
            }
        }
    } else if (self->mode == 1) {
        state->power += 1.0f / (0.3f * 25.0f);
        if (state->power >= 1.0f)
            self->color = MU_LerpColor__FUiUif(0xFFFFFFFF, 0xFF666666,
                                               RandomRange(0.0f, 1.0f));
        else
            self->color = MU_LerpColor__FUiUif(0xFF222222, 0xFFFFFFFF, state->power);

        if (self->phase == 0) {
            unsigned int i;

            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L20_0033AA58, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            GetWorldPoint(&state->ends[0], self, &D_L20_0023E4C0[0]);
            GetWorldPoint(&state->ends[1], self, &D_L20_0023E4C0[1]);
            for (i = 0; i < 5; i++) {
                if (state->sparks[i] != 0)
                    Electric_Stop__FP13Electric_Data(state->sparks[i]);
                else
                    state->sparks[i] = Electric_GetPooledData__Fv();
                if (state->sparks[i] != 0)
                    Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(
                        state->sparks[i], &D_L20_00206C78, &state->ends[0], &state->ends[1],
                        &self->forward);
            }
            self->timer = 0.0f;
            self->phase = 1;
        } else if (self->phase == 1) {
            VEC3 from[2];
            VEC3 to[2];

            self->timer += 1.0f / (3.0f * 25.0f);
            if (self->timer > 1.0f)
                self->timer = 1.0f;
            GetWorldPoint(&from[0], self, &D_L20_0023E4C0[0]);
            GetWorldPoint(&from[1], self, &D_L20_0023E4C0[1]);
            GetWorldPoint(&to[0], self, &D_L20_0023E4D8[0]);
            GetWorldPoint(&to[1], self, &D_L20_0023E4D8[1]);
            Lerp(&state->ends[0], &from[0], &to[0], self->timer);
            Lerp(&state->ends[1], &from[1], &to[1], self->timer);
            UpdateSparks(state->sparks);
            if (self->timer >= 1.0f) {
                FadeOutSparks(state->sparks);
                self->phase = 2;
            }
        } else if (self->phase == 2) {
            UpdateSparks(state->sparks);
            if (state->sparks[0] == 0 || IsFinished(state->sparks[0])) {
                FreeSparks(state->sparks);
                self->phase = 0;
                return;
            }
        }

        if ((rand() & 7) == 0) {
            SPARK_WedgeEmitter emitter;

            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L20_0033AA50, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            emitter.config = D_L20_0023E4F0;
            Copy(&emitter.matrix.row[0], &self->forward);
            Negate(&emitter.matrix.row[1], &self->right);
            Copy(&emitter.matrix.row[2], &self->up);
            GetWorldPoint(&emitter.pos, self, &D_L20_0023E4D8[0]);
            emitter.field_38 = 0.52359879f;
            emitter.field_3C = 0.52359879f;
            emitter.field_30 = 0.0500000007f;
            emitter.field_34 = 0.100000001f;
            emitter.floorHeight = self->pos.y;
            emitter.field_44 = 1.0f;
            EmitParticles__FiPC18SPARK_WedgeEmitteriff(D_L20_00206C70, &emitter, 10, 0.0f, 0.0f);
            GetWorldPoint(&emitter.pos, self, &D_L20_0023E4D8[1]);
            EmitParticles__FiPC18SPARK_WedgeEmitteriff(D_L20_00206C70, &emitter, 10, 0.0f, 0.0f);
        }

        if (state->broken == 0) {
            state->timeLeft -= 1.0f / 25.0f;
            if (state->timeLeft <= 0.0f) {
                FadeOutSparks(state->sparks);
                state->power = 0.0f;
                self->mode = 0;
                self->color = 0xFF222222;
                self->phase = 0;
            }
        }
    }
}
