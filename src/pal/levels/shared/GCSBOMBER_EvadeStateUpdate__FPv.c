/* GCSBOMBER_EvadeStateUpdate__FPv -- 604 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Slides the bomber along its evade line with an eased progress while it keeps
 * aiming at the target and banks with the movement; at the end it blends back
 * to the hover motor and returns to the idle state.
 *
 * The general orientation helper gets the bomber's own forward vector here, so its
 * closing copy changes nothing and leaves no code in the retail function.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_103560.c.
 */

typedef struct Obj Obj;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 forward;
    Vec3 up;
} Axes;

typedef struct {
    int unk_00;
    void (*step)(Obj *obj);
    void (*enter)(Obj *obj);
    void (*leave)(Obj *obj);
    char pad_10[0x0C];
} State;

typedef struct {
    State *states;
    int count;
} StateSet;

typedef struct {
    char pad_00[0x6C];
    float time_step;
    float ramp;
    char preset[4];
} Config;

typedef struct {
    char pad_00[0x1C];
    int follower;
} Attachment;

struct Slot {
    int handler;
    float time;
    float delay;
    char pad_0C[0x4C];
};

struct Queue {
    struct Slot slots[3];
    unsigned int head;
    unsigned int count;
};

struct Obj {
    int unk_000;
    int state;
    float time;
    Attachment *attachment;
    char pad_010[0x40];
    Vec3 direction;
    float distance;
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 pos;
    char pad_090[0x64];
    struct Queue queue;
    char pad_204[0x0C];
    Vec3 start;
    Vec3 target_forward;
    char pad_228[0x10];
    float turn_rate;
    Config *config;
};

extern StateSet D_L24_0025AF28;
extern char D_L24_003A2EC8[];
extern Axes D_L24_003A30A8;

extern void GCSBOMBER_AimAtTarget__FP15GCSBOMBER_ActorPC4VEC3(char *obj, void *target);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(Vec3 *current, float *rate, Vec3 *target, float step, float scale);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);
extern char *GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(struct Queue *queue, int handler, float delay);
extern void GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(char *handle, char *preset);
extern void GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(void *out, void *entry, float weight);
extern void VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(void *out, void *matrix, Vec3 *offset, int unused);

static __inline__ void CopyVector(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Orient(Obj *obj, Vec3 *forward, Vec3 *up)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&obj->right, &obj->up, forward, up, &obj->right);
    CopyVector(&obj->forward, forward);
}

static __inline__ void Sub3(Vec3 *dst, Vec3 *a, Vec3 *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static __inline__ void AddScaled3(Vec3 *dst, Vec3 *base, Vec3 *dir, float scale)
{
    dst->x = base->x + dir->x * scale;
    dst->y = base->y + dir->y * scale;
    dst->z = base->z + dir->z * scale;
}

static __inline__ void SetState(Obj *obj, int state)
{
    State *current = D_L24_0025AF28.states + obj->state;

    if (current->leave != 0) {
        current->leave(obj);
    }
    obj->state = state;
    if (D_L24_0025AF28.states[state].enter != 0) {
        D_L24_0025AF28.states[state].enter(obj);
    }
}

static __inline__ float TrapezoidCurve(float time, float ramp)
{
    float end = 1.0f - ramp;

    if (time < ramp) {
        return time * 0.5f * time / (ramp * end);
    }
    if (time > end) {
        float rest = 1.0f - time;

        return 1.0f - rest * 0.5f * rest / (ramp * end);
    }
    return (time - ramp * 0.5f) / end;
}

void GCSBOMBER_EvadeStateUpdate__FPv(Obj *obj)
{
    Axes *world = &D_L24_003A30A8;
    Config *config = obj->config;
    float time;

    GCSBOMBER_AimAtTarget__FP15GCSBOMBER_ActorPC4VEC3((char *)obj, D_L24_003A2EC8);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&obj->forward, &obj->turn_rate, &obj->target_forward, 10.0f * (1.0f / 25.0f), 0.716531277f);
    Orient(obj, &obj->forward, &world->up);
    time = obj->time + config->time_step;
    if (time >= 1.0f) {
        GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(&obj->queue, (int)GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf, 1.0f / (0.65f * 25.0f)), config->preset);
        SetState(obj, 2);
    } else {
        Vec3 old;
        Vec3 moved;
        float scale;

        obj->time = time;
        scale = obj->distance * TrapezoidCurve(time, config->ramp);
        old = obj->pos;
        AddScaled3(&obj->pos, &obj->start, &obj->direction, scale);
        Sub3(&moved, &obj->pos, &old);
        VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(&obj->attachment->follower, &obj->right, &moved, 0);
    }
}
