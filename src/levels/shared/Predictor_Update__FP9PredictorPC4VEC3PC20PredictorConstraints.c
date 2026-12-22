/* Predictor_Update__FP9PredictorPC4VEC3PC20PredictorConstraints -- 964 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Follows a moving point on the ground plane: measures its speed, heading and their
 * changes since the last frame, keeps each inside its allowed range and filters it
 * with its own spring.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC2 {
    float x;
    float z;
} VEC2;

typedef struct Range {
    float min;
    float max;
} Range;

typedef struct PredictorConstraint {
    Range range;                    /* 0x00 */
    float damping;                  /* 0x08 */
    float gain;                     /* 0x0C */
} PredictorConstraint;

typedef struct PredictorConstraints {
    PredictorConstraint speed;      /* 0x00 */
    PredictorConstraint acceleration;   /* 0x10 */
    PredictorConstraint turn;       /* 0x20 */
    PredictorConstraint turnChange; /* 0x30 */
} PredictorConstraints;

typedef struct Motion {
    float speed;
    float acceleration;
    float turn;
    float turnChange;
} Motion;

typedef struct Predictor {
    VEC2 position;                  /* 0x00 */
    float heading;                  /* 0x08 */
    Motion current;                 /* 0x0C */
    Motion smooth;                  /* 0x1C */
    Motion rate;                    /* 0x2C */
} Predictor;

extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern float fabsf(float x);

static __inline__ float Clamp(float value, const Range *range)
{
    const float *result = &value;
    const float *max = &range->max;

    if (value < range->min)
        result = &range->min;
    else if (*max < value)
        result = max;
    return *result;
}

static __inline__ int IsZero(float value)
{
    int zero = 1;

    if (!(fabsf(value) <= 1e-5f))
        zero = 0;
    return zero;
}

static __inline__ float LengthSquared(const VEC2 *v) { return v->x * v->x + v->z * v->z; }

/* Scales a vector to unit length and returns the length it had. */
static __inline__ float Normalize(VEC2 *v)
{
    float one = 1.0f;
    float scale = LengthSquared(v);
    float length;

    if (scale < 9.5367431640625e-07f)
        return 0.0f;
    length = sqrtf(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

static __inline__ void Filter(float *smooth, float *rate, float target,
                              const PredictorConstraint *constraint)
{
    float step = (*rate + (*smooth - target) * constraint->damping) * constraint->gain;
    float next = step + (*smooth - target) * constraint->gain;

    *rate = step - next * constraint->damping;
    *smooth = next + target;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.14159274f)
        angle -= 6.28318548f;
    else if (angle < -3.14159274f)
        angle += 6.28318548f;
    return angle;
}

void Predictor_Update__FP9PredictorPC4VEC3PC20PredictorConstraints(
    Predictor *self, const VEC3 *position, const PredictorConstraints *limits)
{
    VEC2 direction;
    float speed;
    float heading;
    float acceleration;
    float turn;
    float turnChange;
    unsigned char still;

    direction.x = position->x - self->position.x;
    direction.z = position->z - self->position.z;
    speed = Normalize(&direction);
    heading = self->heading;
    acceleration = speed - self->current.speed;
    still = IsZero(speed);
    if (!still)
        heading = atan2f(direction.z, direction.x);
    turn = WrapAngle(heading - self->heading);
    turnChange = turn - self->current.turn;

    self->current.speed = Clamp(speed, &limits->speed.range);
    self->current.acceleration = Clamp(acceleration, &limits->acceleration.range);
    self->current.turn = Clamp(turn, &limits->turn.range);
    self->current.turnChange = Clamp(turnChange, &limits->turnChange.range);

    Filter(&self->smooth.speed, &self->rate.speed, self->current.speed, &limits->speed);
    Filter(&self->smooth.acceleration, &self->rate.acceleration, self->current.acceleration, &limits->acceleration);
    Filter(&self->smooth.turn, &self->rate.turn, self->current.turn, &limits->turn);
    Filter(&self->smooth.turnChange, &self->rate.turnChange, self->current.turnChange, &limits->turnChange);

    self->position.x = position->x;
    self->position.z = position->z;
    self->heading = heading;
}
