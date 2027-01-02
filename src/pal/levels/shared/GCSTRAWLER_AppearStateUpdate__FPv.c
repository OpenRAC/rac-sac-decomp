/* GCSTRAWLER_AppearStateUpdate__FPv -- 676 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Plays the arrival of the trawler on the mission screen: it slides in from an
 * offset with an eased progress, starts hovering and aiming on the way, and
 * changes state once it has arrived.
 */

typedef unsigned char u8;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[3];
    VEC3 pos;
} MATRIX43;

struct MotorData;
typedef void (*MotorUpdate)(MATRIX43 *matrix, struct MotorData *data, float dt);

typedef struct Motor {
    int words[68];
} Motor;

typedef struct HoverMotorConfig {
    float unk_00;
} HoverMotorConfig;

typedef struct Config {
    int kind;                               /* 0x00 */
    char pad_04[0x7C];
    HoverMotorConfig hover;                 /* 0x80 */
} Config;

typedef struct Self {
    int unk_00;                             /* 0x00 */
    int state;                              /* 0x04 */
    char pad_08[4];
    float progress;                         /* 0x0C */
    float speed;                            /* 0x10 */
    float slowDownAt;                       /* 0x14 */
    float slowDownScale;                    /* 0x18 */
    float slideScale;                       /* 0x1C */
    VEC3 offset;                            /* 0x20 */
    u8 motorStarted;                        /* 0x2C */
    float aimDelay;                         /* 0x30 */
    float aimSpeed;                         /* 0x34 */
    char pad_38[0x74];
    MATRIX43 matrix;                        /* 0xAC */
    MATRIX43 turretLocal;                   /* 0xDC */
    MATRIX43 turret;                        /* 0x10C */
    MATRIX43 turretDraw;                    /* 0x13C */
    Motor motor;                            /* 0x16C */
    VEC3 home;                              /* 0x27C */
    char pad_288[0x18];
    float scale;                            /* 0x2A0 */
    char pad_2A4[0xA0];
    const Config *config;                   /* 0x344 */
    char pad_348[0x130];
    float fade;                             /* 0x478 */
} Self;

typedef struct StateInfo {
    int unk_00;                             /* 0x00 */
    int unk_04;                             /* 0x04 */
    void (*enter)(Self *self);              /* 0x08 */
    void (*leave)(Self *self);              /* 0x0C */
    int rest[3];                            /* 0x10 */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;                /* 0x00 */
    int unk_04;                             /* 0x04 */
} StateTable;

extern StateTable D_L24_0025C608[];
extern VEC3 D_L24_003A2EC8;
extern VEC3 D_L24_0025C208;
extern char D_L24_003A5060[];

extern void GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(
    MATRIX43 *matrix, struct MotorData *data, float dt);
extern struct MotorData *GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(
    Motor *motor, MotorUpdate update, float blendTime);
extern void GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(
    struct MotorData *data, const HoverMotorConfig *config);
extern void GCSTRAWLER_AimAtTargetAndUpdate__FP16GCSTRAWLER_ActorPC4VEC3(Self *self, const VEC3 *target);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int op, MATRIX43 *m, float x, float y, float z);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const void *model, int index);
extern void MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(MATRIX43 *out, int op,
    const MATRIX43 *m, float x, float y, float z);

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

/* Fast then slow: linear at first, then quadratic. */
static __inline__ float SlideAmount(float t, float scale, float slowDownAt, float slowDownScale)
{
    float left = scale - t * scale;

    if (slowDownAt * scale <= left) {
        return 2.0f * (t * scale);
    }
    return 1.0f - (1.0f - t) * slowDownScale * left;
}

static __inline__ void ChangeState(Self *self, int state)
{
    const StateInfo *info = &D_L24_0025C608[self->config->kind].states[self->state];

    if (info->leave != 0) {
        info->leave(self);
    }
    self->state = state;
    info = &D_L24_0025C608[self->config->kind].states[state];
    if (info->enter != 0) {
        info->enter(self);
    }
}

void GCSTRAWLER_AppearStateUpdate__FPv(Self *self)
{
    const Config *config = self->config;
    float t = self->progress + self->speed;
    float amount;

    if (t >= 1.0f) {
        VEC_Add(&self->matrix.pos, &self->home, &self->offset);
        ChangeState(self, 3);
        return;
    }
    self->progress = t;
    VEC_AddScaled(&self->matrix.pos, &self->home, &self->offset,
        SlideAmount(t, self->slideScale, self->slowDownAt, self->slowDownScale));

    amount = t * self->aimSpeed + self->aimDelay;
    if (amount >= 0.0f) {
        float modelScale;

        if (!self->motorStarted) {
            self->motorStarted = 1;
            GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(
                GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(
                    &self->motor,
                    GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf,
                    1.0f / (0.35f * 25.0f)),
                &config->hover);
        }
        GCSTRAWLER_AimAtTargetAndUpdate__FP16GCSTRAWLER_ActorPC4VEC3(self, &D_L24_003A2EC8);
        MatrixMul__FP8MATRIX43PC8MATRIX43T1(&self->turret, &self->turretLocal, &self->matrix);
        MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &self->turret,
            self->scale, self->scale, self->scale);
        modelScale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(D_L24_003A5060, 0);
        MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(&self->turretDraw, 0, &self->turret,
            D_L24_0025C208.x, D_L24_0025C208.y, D_L24_0025C208.z);
        MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &self->turretDraw,
            modelScale, modelScale, modelScale);
        self->fade = 1.0f - amount;
    }
}
