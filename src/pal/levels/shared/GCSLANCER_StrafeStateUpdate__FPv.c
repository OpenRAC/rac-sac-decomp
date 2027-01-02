/* GCSLANCER_StrafeStateUpdate__FPv -- 752 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a lancer along its strafe path with an ease at both ends, switches
 * the laser off when the path is done, aims at the strafe target and rebuilds
 * the world matrix.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10C9C0.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} QUAT;

typedef struct {
    VEC3 row[3];
    VEC3 pos;
} MATRIX43;

typedef struct GCSLANCER_Actor GCSLANCER_Actor;

typedef struct {
    char pad_00[8];
    void (*enter)(GCSLANCER_Actor *self); /* 0x08 */
    void (*leave)(GCSLANCER_Actor *self); /* 0x0C */
    char pad_10[0xC];
} State;

typedef struct {
    State *states;
    int count;
} StateSet;

typedef struct {
    char pad_00[0x70];
    float strafeStep; /* 0x70 */
    float strafeRamp; /* 0x74 */
} GCSLANCER_Config;

typedef struct {
    char pad_00[0x88];
    VEC3 target; /* 0x88 */
    char pad_94[0xC];
    int mode;    /* 0xA0 */
} GCSLASER_Instance;

typedef struct {
    int unk_00;
} GCSLASER_Type;

struct GCSLANCER_Actor {
    char pad_00[4];
    int state;                /* 0x004 */
    float time;               /* 0x008 */
    VEC3 start;               /* 0x00C */
    VEC3 unk_18;              /* 0x018 */
    VEC3 unk_24;              /* 0x024 */
    char pad_30[8];
    VEC3 dir;                 /* 0x038 */
    float length;             /* 0x044 */
    MATRIX43 local;           /* 0x048 */
    MATRIX43 world;           /* 0x078 */
    QUAT rotation;            /* 0x0A8 */
    VEC3 pos;                 /* 0x0B8 */
    char pad_C4[0x12C];
    VEC3 origin;              /* 0x1F0 */
    QUAT targetRotation;      /* 0x1FC */
    float scale;              /* 0x20C */
    char pad_210[0x10];
    float rotationSpeed;      /* 0x220 */
    GCSLANCER_Config *config; /* 0x224 */
    char pad_228[0x104];
    GCSLASER_Instance laser;  /* 0x32C */
};

extern StateSet D_L24_0025B778;
extern GCSLASER_Type g_gcslancer_laser_type;

extern void GCSLASER_Deactivate__FP17GCSLASER_InstancePC13GCSLASER_Type(GCSLASER_Instance *laser, const GCSLASER_Type *type);
extern void GCSLANCER_GetStrafeTarget__FP4VEC3PC4VEC3PC16GCSLANCER_Config(VEC3 *out, const VEC3 *offset, const GCSLANCER_Config *config);
extern void GCSLANCER_AimAtTarget__FP15GCSLANCER_ActorPC4VEC3N21(GCSLANCER_Actor *self, const VEC3 *target, const VEC3 *b, const VEC3 *c);
extern void MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(QUAT *rotation, float *speed, const QUAT *target, float strength, float damping);
extern void Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT(MATRIX43 *m, QUAT *q);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, MATRIX43 *a, MATRIX43 *b);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int flag, MATRIX43 *m, float x, float y, float z);

static __inline__ void SetState(GCSLANCER_Actor *self, int state)
{
    State *s = D_L24_0025B778.states + self->state;

    if (s->leave != 0) {
        s->leave(self);
    }
    self->state = state;
    s = D_L24_0025B778.states + state;
    if (s->enter != 0) {
        s->enter(self);
    }
}

static __inline__ int GetMode(const GCSLASER_Instance *laser)
{
    return laser->mode;
}

static __inline__ float Ease(float t, float ramp)
{
    float slope = 1.0f - ramp;

    if (t < ramp) {
        return t * 0.5f * t / (ramp * slope);
    }
    if (t > slope) {
        float r = 1.0f - t;

        return 1.0f - r * 0.5f * r / (ramp * slope);
    }
    return (t - ramp * 0.5f) / slope;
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

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

void GCSLANCER_StrafeStateUpdate__FPv(GCSLANCER_Actor *self)
{
    GCSLANCER_Config *config = self->config;
    int mode = GetMode(&self->laser);
    float t = self->time;
    VEC3 base;
    VEC3 offset;
    VEC3 target;
    MATRIX43 m;

    if (mode != 1 && mode != 2) {
        if (t >= 1.0f) {
            if (mode == 0) {
                SetState(self, 2);
                return;
            }
        } else {
            t += config->strafeStep;
            if (t >= 1.0f) {
                GCSLASER_Deactivate__FP17GCSLASER_InstancePC13GCSLASER_Type(&self->laser, &g_gcslancer_laser_type);
                t = 1.0f;
            }
            self->time = t;
        }
    }
    {
        float eased = Ease(t, config->strafeRamp);

        Add(&base, &self->origin, &self->start);
        AddScaled(&self->pos, &base, &self->dir, self->length * eased);
    }
    Sub(&offset, &self->pos, &self->start);
    GCSLANCER_GetStrafeTarget__FP4VEC3PC4VEC3PC16GCSLANCER_Config(&target, &offset, config);
    self->laser.target = target;
    GCSLANCER_AimAtTarget__FP15GCSLANCER_ActorPC4VEC3N21(self, &target, &self->unk_18, &self->unk_24);
    MU_DampedSpringSlerp__FP4QUATPfPC4QUATff(&self->rotation, &self->rotationSpeed, &self->targetRotation, 15.0f * (1.0f / 25.0f), 0.606530666f);
    Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT(&m, &self->rotation);
    m.pos = self->pos;
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(&self->world, &self->local, &m);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &self->world, self->scale, self->scale, self->scale);
}
