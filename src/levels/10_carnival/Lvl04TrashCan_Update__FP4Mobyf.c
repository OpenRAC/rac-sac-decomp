/* Lvl04TrashCan_Update__FP4Mobyf -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates a trash can that was hit: its swing decays and its matrix is rebuilt from
 * the starting one until the timer runs out. The rotation angle is multiplied by zero,
 * as in the retail, so the can does not actually turn.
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

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

struct Moby;

typedef struct TrashCanState {
    unsigned short handle; /* 0x00 */
    unsigned char kind; /* 0x02 */
    unsigned char grid; /* 0x03 */
    struct Moby *owner; /* 0x04 */
    MATRIX4 start; /* 0x08 */
    VEC3 axis; /* 0x48 */
    float angle; /* 0x54 */
    float rate; /* 0x58 */
    float swing; /* 0x5C */
} TrashCanState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x5];
    unsigned char mode; /* 0x45 */
    char pad_46[0x12];
    TrashCanState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
    char pad_68[0x8];
    float timer; /* 0x70 */
} Moby;

extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *out, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *matrix, const MATRIX3 *rotation);

void Lvl04TrashCan_Update__FP4Mobyf(Moby *self, float dt)
{
    TrashCanState *state = self->state;

    if (self->mode == 1) {
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            self->timer = 0.0f;
            self->mode = 0;
            self->flags |= 0x10;
        } else {
            MATRIX3 rotation;

            state->angle += state->rate;
            state->swing *= 0.97f;
            VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(&rotation, &state->axis, state->swing * 0.2f * 0.0f);
            VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &state->start, &rotation);
        }
    }
}
