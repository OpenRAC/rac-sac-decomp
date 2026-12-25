/* Update__18BoltThief_JumpDownf -- 1164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the jump down along its path: walks to the edge, leaves it with the speed
 * that reaches the next point, falls under gravity while turning towards that
 * point and lands when a ray along the movement meets the world.
 * The w component of the turning direction is set but never read here.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct JumpPath {
    int unk_00;
    VEC4 *points;               /* 0x04 */
} JumpPath;

typedef struct JumpDownData {
    JumpPath *path;             /* 0x00 */
    float dirX;                 /* 0x04 */
    float dirZ;                 /* 0x08 */
    int point;                  /* 0x0C */
    float turnSpeed;            /* 0x10 */
    float turnAngle;            /* 0x14 */
    float fallSpeed;            /* 0x18 */
    float speed;                /* 0x1C */
    int frames;                 /* 0x20 */
} JumpDownData;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
} Moby;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

typedef struct SpringParams {
    float unk_00;
    float unk_04;
    float unk_08;
} SpringParams;

typedef struct JumpTuning {
    float gravity;              /* 0x00 */
    SpringParams turn;          /* 0x04 */
    int minFrames;              /* 0x10 */
} JumpTuning;

typedef struct StateMachine {
    char pad_00[0xC];
    JumpDownData *data;            /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct BoltThief_JumpDown {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} BoltThief_JumpDown;

extern float D_L16_002B7818;
extern const JumpTuning D_L16_002B7A58;

extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *pos, float height, float *floor, int snap);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int restart,
                                               float start);
extern float sqrtf(float x);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(Moby *matrix, float *speed, float *angle,
                                                                      const VEC4 *dir, const SpringParams *spring);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *distance, CollSurfaceInfo *info,
                                                                             const VEC4 *pos, const VEC4 *dir,
                                                                             float length, int flags, int a, int b,
                                                                             unsigned int c);

static __inline__ void AddScaled(VEC4 *out, const VEC4 *dir, float scale)
{
    out->x += dir->x * scale;
    out->y += dir->y * scale;
    out->z += dir->z * scale;
}

static __inline__ void Add(VEC4 *out, const VEC4 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC4 *out, const VEC4 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void FlatDelta(VEC4 *out, const VEC4 *to, const VEC4 *from)
{
    out->x = to->x - from->x;
    out->y = to->z - from->z;
}

static __inline__ void FlatDirection(VEC4 *out, const VEC4 *to, const VEC4 *from, const VEC4 *fallback)
{
    float lengthSq;

    out->x = to->x - from->x;
    out->z = to->z - from->z;
    lengthSq = out->x * out->x + out->z * out->z;
    if (lengthSq < 9.5367431640625e-7f) {
        out->x = fallback->x;
        out->z = fallback->z;
    } else {
        float scale = 1.0f / sqrtf(lengthSq);

        out->x = scale * out->x;
        out->z = scale * out->z;
    }
}

static __inline__ void ScaleFlat(VEC4 *out, const VEC4 *v, float scale)
{
    out->x = scale * v->x;
    out->z = scale * v->z;
}

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float FlatLength(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->z * v->z);
}

static __inline__ void MoveOrLand(Moby *moby, JumpDownData *data, VEC4 *pos, const VEC4 *velocity)
{
    VEC4 dir;
    CollSurfaceInfo info;
    float distance;
    float length = Length(velocity);

    Scale(&dir, velocity, 1.0f / length);
    if (--data->frames <= 0
        && MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, pos, &dir, length,
                                                                             0x38, 0, 0, 0)) {
        AddScaled(pos, &dir, distance);
        data->point = 3;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 23, 0.125f, 0, 1, 0.0f);
    } else {
        Add(pos, velocity);
    }
}

static __inline__ float FallTime(float height, float gravity)
{
    return sqrtf(height * -2.0f / gravity);
}

void Update__18BoltThief_JumpDownf(BoltThief_JumpDown *self, float dt)
{
    JumpDownData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    VEC4 *target = &data->path->points[data->point];
    VEC4 dir;                   /* on the edge only x and y, the horizontal offset */

    if (data->point == 1) {
        AddScaled(&moby->pos, &moby->forward, D_L16_002B7818);
        GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);
        FlatDelta(&dir, target, &moby->pos);
        if (dir.x * data->dirX + dir.y * data->dirZ <= 0.0f) {
            VEC3 jump;
            float time;
            float speed;

            data->point = 2;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 22, 0.125f, 0, 1, 0.0f);
            data->fallSpeed = 0.0f;
            Subtract(&jump, &target[1], &moby->pos);
            time = FallTime(jump.y, D_L16_002B7A58.gravity);
            speed = FlatLength(&jump) / time;
            data->frames = D_L16_002B7A58.minFrames;
            data->turnSpeed = 0.0f;
            data->turnAngle = 0.0f;
            data->speed = speed;
        }
    } else if (data->point == 2) {
        VEC4 velocity;

        dir.y = 0.0f;
        dir.w = 1.0f;
        FlatDirection(&dir, target, &moby->pos, &moby->forward);
        GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &data->turnSpeed, &data->turnAngle, &dir,
                                                                  &D_L16_002B7A58.turn);
        data->fallSpeed -= D_L16_002B7A58.gravity;
        velocity.y = data->fallSpeed;
        ScaleFlat(&velocity, &moby->forward, data->speed);
        MoveOrLand(moby, data, &moby->pos, &velocity);
    }
}
