/* Lvl02Zapper_Update__FP4Mobyf -- 1640 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits sparks until an electrified gadget bot steps between the two poles,
 * then strikes that bot with electric arcs and links the poles for good.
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

typedef struct Electric_Config Electric_Config;

typedef struct Electric_Data {
    char pad_00[0x30];
    signed char state;              /* 0x30 */
} Electric_Data;

typedef struct Moby Moby;

typedef struct ZapperParams {
    Moby *other;                    /* 0x00 */
} ZapperParams;

typedef struct ZapperState {
    int linked;                     /* 0x00 */
    char pad_04[8];
    Electric_Data *arcs[3];         /* 0x0C */
    VEC3 start;                     /* 0x18 */
    VEC3 end;                       /* 0x24 */
    Moby *target;                   /* 0x30 */
    int sound;                      /* 0x34 */
} ZapperState;

struct Moby {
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
    char pad_46[0xE];
    ZapperParams *params;           /* 0x54 */
    ZapperState *state;             /* 0x58 */
    char pad_5C[8];
    unsigned char flags;            /* 0x64 */
    char pad_65[7];
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
    char pad_74[0xC];
};

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    unsigned int mobyCount;         /* 0x3C */
} MobyType;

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

extern int D_L04_0028A93C;
extern const Electric_Config D_L04_0028A940;
extern const Electric_Config D_L04_0028A988;
extern const VEC3 D_L04_002CD808;
extern const char D_L04_002CD818[];

extern int rand(void);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void EmitParticles__FiPC18SPARK_WedgeEmitteriff(int pool, const SPARK_WedgeEmitter *emitter,
                                                      int count, float a, float b);
extern MobyType *GadgetBot_GetType__Fv(void);
extern int GadgetBot_IsElectrified__FP4Moby(Moby *bot);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(const Moby *moby, VEC4 *pos, int a, int b);
extern Electric_Data *Electric_GetPooledData__Fv(void);
extern void Electric_Update__FP13Electric_Data(Electric_Data *data);
extern void Electric_Stop__FP13Electric_Data(Electric_Data *data);
extern void Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(
    Electric_Data *data, const Electric_Config *config, const VEC3 *from, const VEC3 *to,
    const VEC3 *up);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
    const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);

/* A random number from min to min + range. */
static __inline__ float RandomFrom(float min, float range)
{
    return rand() * 4.65661287e-10f * range + min;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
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

static __inline__ void CopyXYZ(VEC3 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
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

static __inline__ void UpdateArcs(Electric_Data **arcs)
{
    unsigned int i;

    for (i = 0; i < 3; i++)
        Electric_Update__FP13Electric_Data(arcs[i]);
}

static __inline__ VEC3 *Row(MATRIX3 *m, int i)
{
    return &m->row[i];
}

static __inline__ void EmitSparks(const Moby *self)
{
    SPARK_WedgeEmitter emitter;

    emitter.config = D_L04_002CD818;
    Negate(Row(&emitter.matrix, 0), &self->right);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(Row(&emitter.matrix, 2), Row(&emitter.matrix, 1),
                                       Row(&emitter.matrix, 0));
    GetWorldPoint(&emitter.pos, self, &D_L04_002CD808);
    emitter.field_38 = 0.52359879f;
    emitter.field_3C = 0.52359879f;
    emitter.field_30 = 0.0500000007f;
    emitter.field_34 = 0.100000001f;
    emitter.field_44 = 1.0f;
    emitter.floorHeight = self->pos.y;
    EmitParticles__FiPC18SPARK_WedgeEmitteriff(D_L04_0028A93C, &emitter, 10, 0.0f, 0.0f);
}

void Lvl02Zapper_Update__FP4Mobyf(Moby *self, float dt)
{
    ZapperParams *params = self->params;
    ZapperState *state = self->state;

    if (self->mode == 0) {
        self->timer -= 1.0f / 25.0f;
        if (self->timer <= 0.0f) {
            EmitSparks(self);
            self->timer = RandomFrom(0.5f, 1.5f);
        }

        {
            VEC3 middle;
            unsigned int i;

            Subtract(&middle, &params->other->pos, &self->pos);
            AddScaled(&middle, &self->pos, &middle, 0.5f);
            for (i = 0; i < GadgetBot_GetType__Fv()->mobyCount; i++) {
                Moby *bot = &GadgetBot_GetType__Fv()->mobys[i];

                if ((bot->flags & 1) && GadgetBot_IsElectrified__FP4Moby(bot)) {
                    if (DistanceSquared(&bot->pos, &middle) <= 1.0f) {
                        VEC4 target;
                        unsigned int j;

                        MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(bot, &target, 0, 0);
                        CopyXYZ(&state->end, &target);
                        for (j = 0; j < 3; j++) {
                            state->arcs[j] = Electric_GetPooledData__Fv();
                            Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(
                                state->arcs[j], &D_L04_0028A940, &state->end, &state->start,
                                &self->forward);
                        }
                        state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
                            0x6DBE0EA3, 0x148EC45E, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                        state->target = bot;
                        self->mode = 1;
                        self->timer = 0.0f;
                        return;
                    }
                }
            }
        }
    } else if (self->mode == 1) {
        VEC4 target;

        MOBY_GetMobyTargetPos__FPC4MobyP4VEC4bT2(state->target, &target, 0, 0);
        CopyXYZ(&state->end, &target);
        self->timer += 1.0f / (0.5f * 25.0f);
        if (self->timer > 1.0f)
            self->timer = 1.0f;
        self->color = MU_LerpColor__FUiUif(0xFF000000, 0xFFFF8888, self->timer);
        UpdateArcs(state->arcs);
        if (IsFinished(state->arcs[0])) {
            unsigned int i;

            GetWorldPoint(&state->end, params->other, &D_L04_002CD808);
            for (i = 0; i < 3; i++) {
                Electric_Stop__FP13Electric_Data(state->arcs[i]);
                Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(
                    state->arcs[i], &D_L04_0028A988, &state->start, &state->end, &self->forward);
            }
            self->mode = 2;
            self->color = 0xFFFF8888;
        }
    } else if (self->mode == 2) {
        state->linked = 1;
        UpdateArcs(state->arcs);
    }
}
