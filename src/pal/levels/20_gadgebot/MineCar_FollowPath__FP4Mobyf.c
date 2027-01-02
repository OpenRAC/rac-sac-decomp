/* MineCar_FollowPath__FP4Mobyf -- 1976 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the mine car along its path by the given speed and turns it towards the next
 * path point. At either end of the path it bumps instead and returns 0.
 */

typedef struct {
    float x;
    float y;
} VEC2;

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
} VEC4;

typedef struct {
    VEC4 row[3];
} MATRIX3;

typedef struct {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;      /* 0x00 */
    char pad_40[0x14];
    void *params;        /* 0x54 */
    void *state;         /* 0x58 */
} Moby;

typedef struct {
    VEC3 pos;
    float *stop; /* 0x0C */
} PathPoint;

typedef struct {
    int unk_00;
    PathPoint *points;    /* 0x04 */
    float *lengths;       /* 0x08 */
    char pad_0C[8];
    unsigned short count; /* 0x14 */
} Path;

typedef struct {
    Moby *wheel;         /* 0x00 */
    Moby *frontWidget;   /* 0x04 */
    Moby *backWidget;    /* 0x08 */
    Path *path;          /* 0x0C */
} MineCarParams;

typedef struct {
    char pad_00[0x18];
    int point;                /* 0x18 */
    float distance;           /* 0x1C */
    float turnAngle;          /* 0x20 */
    float turnSpeed;          /* 0x24 */
    char pad_28[0x10];
    unsigned int moveSound;   /* 0x38 */
    unsigned int bumpSound;   /* 0x3C */
} MineCarState;

typedef struct {
    float accel;
    float decel;
    float maxSpeed;
} SpringParams;

extern SpringParams D_L20_0023EBF8;

extern void MineCar_SetWidgetPositions__FP4Moby(Moby *self);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int SOUND_IsDone__FUi(unsigned int handle);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int handle, const VEC3 *pos);
extern void CAMSHAKE_VelocityImpulse__FPC4VEC3(VEC3 *v);
extern void CAMDRIVER_AddTargetFrameMotion__FPC4VEC3(const VEC3 *motion);
extern void VEC_ConstructRotYMat3__FP7MATRIX3f(MATRIX3 *matrix, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in, const MATRIX3 *rotation);
extern float sqrtf(float x);
extern float acosf(float x);
extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);
extern int GU_IsPointToLeft__H2Z4VEC4Z4VEC2_PCX01PCX11_b(const VEC4 *dir, const VEC2 *point);
extern void MOBY_Moved__FP4Moby(Moby *moby);

typedef struct {
    unsigned char value;
} Bool;

static __inline__ Bool IsZero(float v)
{
    Bool result;

    result.value = __builtin_fabsf(v) <= 0.00001f;
    return result;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ VEC3 *Scale(VEC3 *out, const VEC3 *a, float s)
{
    out->x = a->x * s;
    out->y = a->y * s;
    out->z = a->z * s;
    return out;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

/* A direction in the ground plane with its own height. */
static __inline__ void SetClimb(VEC3 *out, const VEC4 *dir, float y)
{
    out->x = dir->x;
    out->y = y;
    out->z = dir->z;
}

static __inline__ float LengthXZ(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->z * v->z);
}

/* Unit vector from one point to another in the ground plane. */
static __inline__ void DirectionXZ(VEC4 *out, const VEC3 *to, const VEC3 *from)
{
    VEC3 dir;
    float scale;

    dir.x = to->x - from->x;
    dir.z = to->z - from->z;
    scale = 1.0f / LengthXZ(&dir);
    out->x = scale * dir.x;
    out->z = scale * dir.z;
}

/* Turns the car along the path segment between two points. */
static __inline__ void FaceAlong(Moby *self, const VEC3 *to, const VEC3 *from)
{
    DirectionXZ(&self->matrix.forward, to, from);
    self->matrix.right.x = self->matrix.forward.z;
    self->matrix.right.z = -self->matrix.forward.x;
}

static __inline__ void SubtractFlat(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ float DotFlat(const VEC2 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->z;
}

static __inline__ void SetLengthFlat(VEC2 *out, const VEC2 *in, float length)
{
    float scale = in->x * in->x + in->y * in->y;

    if (scale < 0.00000095367431640625f) {
        *out = *in;
    } else {
        scale = length / sqrtf(scale);
        out->x = scale * in->x;
        out->y = scale * in->y;
    }
}

static __inline__ void SetLength(VEC3 *out, const VEC3 *in, float length)
{
    float squared = in->x * in->x + in->y * in->y + in->z * in->z;
    float root;
    float scale;

    if (squared < 0.00000095367431640625f) {
        *out = *in;
    } else {
        root = sqrtf(squared);
        scale = length / root;
        Scale(out, in, scale);
    }
}

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    return *v < *lo ? lo : *hi < *v ? hi : v;
}

int MineCar_FollowPath__FP4Mobyf(Moby *self, float speed)
{
    MineCarState *state = self->state;
    Path *path = ((MineCarParams *)self->params)->path;
    VEC3 *pos = (VEC3 *)&self->matrix.pos;
    int forward = speed >= 0.0f;

    if ((!forward && state->point == 0 && state->distance - 7.5f * (1.0f / 25.0f) <= 0.0f) || (forward && state->point >= path->count - 1)) {
        if (__builtin_fabsf(speed) >= 2.5f * (1.0f / 25.0f)) {
            VEC3 impulse;

            if (!SOUND_IsHandleValid__FUi(state->bumpSound) || SOUND_IsDone__FUi(state->bumpSound)) {
                state->bumpSound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xA7543F04, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            }
            CAMSHAKE_VelocityImpulse__FPC4VEC3(Scale(&impulse, (VEC3 *)&self->matrix.forward, 500.0f));
            if (forward) {
                FaceAlong(self, &path->points[state->point].pos, &path->points[state->point - 1].pos);
            } else {
                FaceAlong(self, &path->points[1].pos, &path->points[0].pos);
            }
        }
        return 0;
    }

    if (!SOUND_IsHandleValid__FUi(state->moveSound)) {
        state->moveSound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xF13C1ECA, self, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    } else {
        SOUND_SetPosition__FUiPC4VEC3(state->moveSound, (VEC3 *)&self->matrix.pos);
    }
    {
        VEC3 dir;
        VEC3 target;
        VEC3 offset;
        VEC2 heading;
        MATRIX3 rotation;
        VEC3 start;
        VEC3 motion;
        const PathPoint *from = &path->points[state->point];
        const PathPoint *to = &path->points[state->point + 1];
        float length;
        float distance;
        float dot;
        float angle;
        float limit;

        Subtract(&dir, &to->pos, &from->pos);
        length = path->lengths[state->point];
        Scale(&dir, &dir, 1.0f / length);
        {
            float sign = 1.0f;
            float lo;

            if (speed < 0.0f) {
                sign = -1.0f;
            }
            distance = state->distance + sign * (7.5f * (1.0f / 25.0f));
            lo = 0.0f;
            distance = *Clamp(&distance, &lo, &length);
        }
        AddScaled(&target, &from->pos, &dir, distance);
        Subtract(&offset, &target, pos);
        if (offset.x * offset.x + offset.z * offset.z <= 1.0f) {
            state->distance = distance;
            if (forward) {
                if (IsZero(distance - length).value) {
                    state->point++;
                    state->distance = 0.0f;
                }
            } else {
                if (IsZero(distance).value) {
                    state->point--;
                    state->distance = path->lengths[state->point];
                }
            }
        }
        if (forward) {
            SubtractFlat(&heading, &to->pos, pos);
        } else {
            SubtractFlat(&heading, pos, &path->points[state->point].pos);
        }
        SetLengthFlat(&heading, &heading, 1.0f);
        {
            float lo = -1.0f;
            float hi = 1.0f;

            dot = DotFlat(&heading, &self->matrix.forward);
            dot = *Clamp(&dot, &lo, &hi);
        }
        GU_AccelDescel__FPffT0fff(&state->turnAngle, (1.0f - dot) * 0.5f, &state->turnSpeed, D_L20_0023EBF8.accel, D_L20_0023EBF8.decel, D_L20_0023EBF8.maxSpeed);
        angle = state->turnAngle;
        limit = acosf(dot);
        if (limit < angle) {
            angle = limit;
        }
        if (!GU_IsPointToLeft__H2Z4VEC4Z4VEC2_PCX01PCX11_b(&self->matrix.forward, &heading)) {
            angle = -angle;
        }
        VEC_ConstructRotYMat3__FP7MATRIX3f(&rotation, angle);
        VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);

        Copy(&start, pos);
        SetClimb(&motion, &self->matrix.forward, target.y - start.y);
        if (!forward) {
            motion.y = -motion.y;
        }
        SetLength(&motion, &motion, speed);
        Add(pos, pos, &motion);
        MOBY_Moved__FP4Moby(self);
        MineCar_SetWidgetPositions__FP4Moby(self);
        CAMDRIVER_AddTargetFrameMotion__FPC4VEC3(&motion);
    }
    return 1;
}
