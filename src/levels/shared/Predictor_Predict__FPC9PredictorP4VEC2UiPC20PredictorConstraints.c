/* Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints -- 520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Extrapolates a tracked motion a number of frames ahead: speed and turn rate
 * change by their filtered rates, stay inside the allowed ranges and move the
 * position along the resulting heading.
 * Adapted from rac-sac-decomp src/levels/shared/Predictor_Update__FP9PredictorPC4VEC3PC20PredictorConstraints.c.
 */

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

extern float floorf(float x);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ const float *Clamp(const float *value, const float *min, const float *max)
{
    if (*value < *min)
        return min;
    if (*max < *value)
        return max;
    return value;
}

static __inline__ float ClampToRange(float value, const Range *range)
{
    return *Clamp(&value, &range->min, &range->max);
}

static __inline__ float CountSteps(float value, float inverseStep)
{
    return floorf(value * inverseStep + 0.5f);
}

static __inline__ float WrapAngle(float angle)
{
    return angle - CountSteps(angle, 0.159154937f) * 6.28318548f;
}

void Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(
    const Predictor *self, VEC2 *position, unsigned int frames, const PredictorConstraints *limits)
{
    float turnChange;
    float acceleration;
    float heading;
    float speed;
    float turn;
    unsigned int i;

    position->x = self->position.x;
    position->z = self->position.z;
    turnChange = self->smooth.turnChange;
    acceleration = self->smooth.acceleration;
    speed = self->smooth.speed;
    turn = self->smooth.turn;
    heading = self->heading;
    for (i = 0; i < frames; i++) {
        float angle;
        float cosine;
        float sine;

        speed = ClampToRange(speed + acceleration, &limits->speed.range);
        turn = ClampToRange(turn + turnChange, &limits->turn.range);
        angle = WrapAngle(heading + turn);
        heading = angle;
        cosine = cosf(angle);
        sine = sqrtf(1.0f - cosine * cosine);
        if (angle < 0.0f)
            sine = -sine;
        position->x += speed * cosine;
        position->z += speed * sine;
    }
}
