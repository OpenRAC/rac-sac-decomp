/* GCSBOMBER_AppearStateUpdate__FPv -- 1916 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies the bomber in along its parabola, eased and banked into the turn. Near
 * the end it blends to the hover motor and turns toward the target; once it has
 * arrived and is at rest it becomes idle.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_102428.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Flyer Flyer;

typedef struct {
    int unk_00;
    void (*step)(Flyer *o);
    void (*enter)(Flyer *o);
    void (*leave)(Flyer *o);
    char pad_10[0xC];
} State;

typedef struct {
    State *states;
    int count;
} StateSet;

typedef struct {
    char pad_00[0x10];
    float speed;
    char pad_14[0x60];
    char preset[4];
} Config;

typedef struct {
    void (*handler)(void *out, void *entry, float weight);
    float time;
    float delay;
    char pad_0C[0x4C];
} Slot;

typedef struct {
    Slot slots[3];
    unsigned int head;
    unsigned int count;
} Queue;

typedef struct {
    float a;
    float b;
} Cursor;

typedef struct {
    Vec3 forward;
    Vec3 up;
} Axes;

struct Flyer {
    int unk_000;
    int state;
    Vec3 offset;
    float time;
    Vec3 velocity;
    Vec3 gravity;
    float duration;
    Cursor cursor;
    float step;
    Vec3 speed;
    char pad_04C[0x14];
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 pos;
    char pad_090[0x64];
    Queue queue;
    Vec3 start;
    char pad_210[0x2C];
    Config *config;
};

extern StateSet D_L24_0025AF28;
extern Vec3 D_L24_003A2EC8;
extern Axes D_L24_003A3078;

extern float sqrtf(float x);
extern float MU_EstParabolaInterpolatorUpdate__FP26MU_EstParabolaInterpolatorfPC4VEC3T2fff(Cursor *cursor, const Vec3 *velocity, const Vec3 *gravity, float speed, float start, float end, float step);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);
extern void SlerpVec3__FP4VEC3PC4VEC3T1f(Vec3 *out, const Vec3 *from, const Vec3 *to, float t);
extern char *GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(Queue *queue, void (*handler)(void *out, void *entry, float weight), float delay);
extern void GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(char *handle, char *preset);
extern void GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(void *out, void *entry, float weight);
extern void GCSBOMBER_AimAtTarget__FP4VEC3PC15GCSBOMBER_ActorPC4VEC3(Vec3 *out, const Flyer *o, const Vec3 *point);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Set(Vec3 *o, float x, float y, float z)
{
    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void Copy(Vec3 *o, const Vec3 *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ void Add(Vec3 *o, const Vec3 *a, const Vec3 *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

static __inline__ void Sub(Vec3 *o, const Vec3 *a, const Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *o, const Vec3 *a, const Vec3 *b, float k)
{
    o->x = a->x + b->x * k;
    o->y = a->y + b->y * k;
    o->z = a->z + b->z * k;
}

static __inline__ void Scale(Vec3 *o, float k, const Vec3 *v)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Distance(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return Sqrt(x * x + y * y + z * z);
}

static __inline__ float NormalizeOr(Vec3 *o, const Vec3 *v, const Vec3 *fallback)
{
    float square = Dot(v, v);
    float length;

    if (square < 9.5367431640625e-07f) {
        Copy(o, fallback);
        return 0.0f;
    }
    length = Sqrt(square);
    Scale(o, 1.0f / length, v);
    return length;
}

static __inline__ void PathPosition(Vec3 *o, const Vec3 *start, const Vec3 *velocity, const Vec3 *gravity, float t)
{
    float half = t * 0.5f * t;

    Set(o, start->x + velocity->x * t + gravity->x * half, start->y + velocity->y * t + gravity->y * half,
        start->z + velocity->z * t + gravity->z * half);
}

static __inline__ void FollowOne(float *value, float *speed, float goal, float rate, float decay)
{
    float offset = *value - goal;
    float pull = (*speed + offset * rate) * decay;
    float next = pull + offset * decay;

    *speed = pull - next * rate;
    *value = next + goal;
}

static __inline__ void Follow(float *value, float *speed, const float *target, float rate, float decay)
{
    int i;

    for (i = 0; i < 3; i++)
        FollowOne(&value[i], &speed[i], target[i], rate, decay);
}

static __inline__ unsigned char IsLast(const Queue *queue, void (*handler)(void *out, void *entry, float weight))
{
    if (queue->count == 0)
        return 0;
    return queue->slots[(queue->head + queue->count - 1) % 3].handler == handler;
}

static __inline__ void Turn(Vec3 *o, const Vec3 *from, const Vec3 *to, float t)
{
    SlerpVec3__FP4VEC3PC4VEC3T1f(o, from, to, t);
}

static __inline__ void Orient(Flyer *o, Vec3 *forward, Vec3 *up)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&o->right, &o->up, forward, up, &o->right);
    Copy(&o->forward, forward);
}

static __inline__ void SetState(Flyer *o, int state)
{
    State *current = D_L24_0025AF28.states + o->state;

    if (current->leave != 0)
        current->leave(o);
    o->state = state;
    if (D_L24_0025AF28.states[state].enter != 0)
        D_L24_0025AF28.states[state].enter(o);
}

void GCSBOMBER_AppearStateUpdate__FPv(Flyer *o)
{
    Vec3 forward;
    Vec3 up;
    Vec3 target;
    Vec3 path;
    Vec3 other;
    Vec3 before;
    Config *config = o->config;
    float time;
    float last;
    float distance;

    time = MU_EstParabolaInterpolatorUpdate__FP26MU_EstParabolaInterpolatorfPC4VEC3T2fff(&o->cursor, &o->velocity, &o->gravity, config->speed, 0.0f, o->duration, o->step);
    if (o->duration < time)
        time = o->duration;
    last = o->time;
    o->time = time;
    PathPosition(&target, &o->start, &o->velocity, &o->gravity, time);
    AddScaled(&path, &o->velocity, &o->gravity, time);
    Follow(&o->pos.x, &o->speed.x, &target.x, 5.0f * (1.0f / 25.0f), 0.84648168f);
    NormalizeOr(&forward, &path, &o->forward);
    if (time == o->duration) {
        up = o->up;
    } else {
        AddScaled(&other, &path, &o->gravity, last - time);
        NormalizeOr(&before, &other, &forward);
        Sub(&up, &forward, &before);
        Scale(&up, 10.0f, &up);
        up.y += 1.0f;
        NormalizeOr(&up, &up, &o->up);
    }
    Add(&target, &o->start, &o->offset);
    distance = Distance(&target, &o->pos);
    if (distance < 20.0f) {
        Vec3 heading;
        const Axes *world;
        float blend;

        if (!IsLast(&o->queue, GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf))
            GCSENEMY_HoverMotorReset__FP31GCSENEMY_HoverMotorInstanceDataPC25GCSENEMY_HoverMotorConfig(GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(&o->queue, GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf, 1.0f / (0.35f * 25.0f)), config->preset);
        blend = Sqrt(distance * 0.05f);
        GCSBOMBER_AimAtTarget__FP4VEC3PC15GCSBOMBER_ActorPC4VEC3(&heading, o, &D_L24_003A2EC8);
        world = &D_L24_003A3078;
        Turn(&path, &heading, &forward, blend);
        Turn(&other, &world->up, &up, blend);
    } else {
        path = forward;
        other = up;
    }
    Orient(o, &path, &other);
    if (time == o->duration && distance < 0.1f && Dot(&o->speed, &o->speed) < 0.1f * (1.0f / 25.0f) * (0.1f * (1.0f / 25.0f))) {
        o->pos = target;
        SetState(o, 2);
    }
}
