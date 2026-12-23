/* PLAYER_UpdateOrientation__FP6PLAYER -- 696 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rebuilds the three axes of an object from the X and Z of its stored
 * direction, with the forward axis kept level. It then copies the three axes
 * and the position to the matrix the object points to.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_048F68.c.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    Matrix matrix;
    char pad_40[0xB8];
    Vec4 direction;
    char pad_108[0x158];
    Matrix *linked;
} Object;

extern Vec4 G_UpVector;
extern float sqrtf(float x);

static __inline__ void Normalize3(Vec4 *v)
{
    float length;
    float scale;

    length = v->x * v->x + v->y * v->y + v->z * v->z;
    if (length < 9.5367431640625e-07f) {
        return;
    }
    length = sqrtf(length);
    scale = 1.0f / length;
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void Cross3(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

void PLAYER_UpdateOrientation__FP6PLAYER(Object *object)
{
    Matrix *linked;

    object->matrix.forward.x = object->direction.x;
    object->matrix.forward.y = object->matrix.forward.w = 0.0f;
    object->matrix.forward.z = object->direction.z;
    Normalize3(&object->matrix.forward);
    Cross3(&object->matrix.right, &G_UpVector, &object->matrix.forward);
    object->matrix.right.w = 0.0f;
    Normalize3(&object->matrix.right);
    Cross3(&object->matrix.up, &object->matrix.forward, &object->matrix.right);
    object->matrix.up.w = 0.0f;
    linked = object->linked;
    linked->forward.x = object->matrix.forward.x;
    linked->forward.y = object->matrix.forward.y;
    linked->forward.z = object->matrix.forward.z;
    linked->forward.w = object->matrix.forward.w;
    linked->right.x = object->matrix.right.x;
    linked->right.y = object->matrix.right.y;
    linked->right.z = object->matrix.right.z;
    linked->right.w = object->matrix.right.w;
    linked->up.x = object->matrix.up.x;
    linked->up.y = object->matrix.up.y;
    linked->up.z = object->matrix.up.z;
    linked->up.w = object->matrix.up.w;
    linked->position.x = object->matrix.position.x;
    linked->position.y = object->matrix.position.y;
    linked->position.z = object->matrix.position.z;
    linked->position.w = object->matrix.position.w;
}
