/* GCSMEGAROCK_AppearStateUpdate__FPv -- 716 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Plays the arrival of a megarock ship: it slides in from an offset with an eased
 * progress while it aims at a point, starts to hover, then changes state.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCSCORVETTE_AppearStateUpdate__FPv.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[3];
    VEC3 pos;
} MATRIX43;

typedef struct Motor {
    char pad_00[0x110];
} Motor;

typedef struct Config {
    int type;                               /* 0x000 */
    char pad_004[0x114];
    char hoverMotor[1];                     /* 0x118 */
} Config;

typedef struct Actor {
    struct Actor *next;                     /* 0x000 */
    int state;                              /* 0x004 */
    char pad_008[4];
    float progress;                         /* 0x00C */
    float speed;                            /* 0x010 */
    float slowDownAt;                       /* 0x014 */
    float slowDownScale;                    /* 0x018 */
    float slideScale;                       /* 0x01C */
    VEC3 offset;                            /* 0x020 */
    unsigned char motorStarted;             /* 0x02C */
    float hoverDelay;                       /* 0x030 */
    float hoverSpeed;                       /* 0x034 */
    char pad_038[4];
    VEC3 target;                            /* 0x03C */
    char pad_048[0x160];
    MATRIX43 base;                          /* 0x1A8 */
    MATRIX43 motion;                        /* 0x1D8 */
    MATRIX43 world;                         /* 0x208 */
    MATRIX43 modelMatrix;                   /* 0x238 */
    Motor motor;                            /* 0x268 */
    char pad_378[4];
    VEC3 home;                              /* 0x37C */
    char pad_388[0x18];
    float scale;                            /* 0x3A0 */
    char pad_3A4[0x200];
    const Config *config;                   /* 0x5A4 */
    char pad_5A8[0x3C4];
    float unk_96C;                          /* 0x96C */
} Actor;

typedef struct StateInfo {
    int unk_00;                             /* 0x00 */
    int unk_04;                             /* 0x04 */
    void (*enter)(Actor *self);             /* 0x08 */
    void (*exit)(Actor *self);              /* 0x0C */
    int unk_10[3];                          /* 0x10 */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;                /* 0x00 */
    int count;                              /* 0x04 */
} StateTable;

struct GCSENEMY_MotorInstanceData;

extern StateTable D_L24_0025C040[];
extern VEC3 D_L24_0025BBA0;
extern char D_L24_003A4A98[];

extern void GCSMEGAROCK_AimAtTargetAndUpdate__FP17GCSMEGAROCK_ActorPC4VEC3(Actor *self,
    const VEC3 *target);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a,
    const MATRIX43 *b);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int op, MATRIX43 *m,
    float x, float y, float z);
extern void MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(MATRIX43 *out, int op,
    const MATRIX43 *m, float x, float y, float z);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const void *model, int index);
extern void GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(
    MATRIX43 *matrix, struct GCSENEMY_MotorInstanceData *data, float dt);
extern void *GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(
    Motor *motor, void (*update)(MATRIX43 *, struct GCSENEMY_MotorInstanceData *, float),
    float blendTime);
extern void GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(
    void *data, const void *config);

static __inline__ void VEC_Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void VEC_AddHeight(VEC3 *out, const VEC3 *a, float height)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z + height;
}

/* Fast then slow: linear at first, then quadratic. */
static __inline__ float SlideAmount(float t, float scale, float slowDownAt, float slowDownScale)
{
    float left = scale - t * scale;

    if (slowDownAt * scale <= left) {
        return 2.0f * (t * scale);
    }
    return 1.0f - (1.0f - t) * slowDownScale * left;
}

static __inline__ void ChangeState(Actor *self, int state)
{
    const StateInfo *info = &D_L24_0025C040[self->config->type].states[self->state];

    if (info->exit != 0) {
        info->exit(self);
    }
    self->state = state;
    info = &D_L24_0025C040[self->config->type].states[state];
    if (info->enter != 0) {
        info->enter(self);
    }
}

/* Rebuilds the world and model matrices from the local motion. */
static __inline__ void UpdateMatrices(Actor *self)
{
    float baseScale;

    MatrixMul__FP8MATRIX43PC8MATRIX43T1(&self->world, &self->motion, &self->base);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &self->world,
        self->scale, self->scale, self->scale);
    baseScale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(D_L24_003A4A98, 0);
    MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(&self->modelMatrix, 0, &self->world,
        D_L24_0025BBA0.x, D_L24_0025BBA0.y, D_L24_0025BBA0.z);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &self->modelMatrix,
        baseScale, baseScale, baseScale);
}

void GCSMEGAROCK_AppearStateUpdate__FPv(Actor *self)
{
    const Config *config = self->config;
    float t = self->progress + self->speed;
    float hover;
    VEC3 target;

    if (t >= 1.0f) {
        VEC_Add(&self->base.pos, &self->home, &self->offset);
        ChangeState(self, 4);
        return;
    }
    self->progress = t;
    VEC_AddScaled(&self->base.pos, &self->home, &self->offset,
        SlideAmount(t, self->slideScale, self->slowDownAt, self->slowDownScale));

    VEC_AddHeight(&target, &self->target, 1.0f);
    GCSMEGAROCK_AimAtTargetAndUpdate__FP17GCSMEGAROCK_ActorPC4VEC3(self, &target);
    UpdateMatrices(self);

    hover = t * self->hoverSpeed + self->hoverDelay;
    if (hover >= 0.0f) {
        if (!self->motorStarted) {
            self->motorStarted = 1;
            GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(
                GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(
                    &self->motor,
                    GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf,
                    1.0f / (0.35f * 25.0f)),
                config->hoverMotor);
        }
        self->unk_96C = 1.0f - hover;
    }
}
