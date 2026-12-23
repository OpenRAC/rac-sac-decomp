/* Predictor_Reset__FP9PredictorPC7MATRIX4 -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restarts a movement predictor at the given transform: takes the ground
 * position and heading from the matrix and clears every derived motion.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;
    VEC4 up;
    VEC4 fwd;
    VEC4 pos;
} MATRIX4;

typedef struct VEC2 {
    float x;
    float z;
} VEC2;

typedef struct Motion {
    float speed;
    float acceleration;
    float turn;
    float turnChange;
} Motion;

typedef struct Predictor {
    VEC2 position;  /* 0x00 */
    float heading;  /* 0x08 */
    Motion current; /* 0x0C */
    Motion smooth;  /* 0x1C */
    Motion rate;    /* 0x2C */
} Predictor;

extern float atan2f(float y, float x);

void Predictor_Reset__FP9PredictorPC7MATRIX4(Predictor *self, const MATRIX4 *transform)
{
    self->position.x = transform->pos.x;
    self->position.z = transform->pos.z;
    self->heading = atan2f(transform->fwd.z, transform->fwd.x);
    self->smooth.speed = 0.0f;
    self->smooth.acceleration = 0.0f;
    self->smooth.turn = 0.0f;
    self->smooth.turnChange = 0.0f;
    self->rate.speed = 0.0f;
    self->rate.acceleration = 0.0f;
    self->rate.turn = 0.0f;
    self->rate.turnChange = 0.0f;
    self->current.speed = 0.0f;
    self->current.acceleration = 0.0f;
    self->current.turn = 0.0f;
    self->current.turnChange = 0.0f;
}
