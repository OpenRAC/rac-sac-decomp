/* NavCollision_GoToPoint__FP12NavCollisionP7MATRIX4PC4VEC3PC18NavCollisionParamsP17NavCollisionFloor -- 488 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a walker one frame toward a point: leaves the short transition modes,
 * speeds up, falls when it is in the air, turns around what it hits and puts it
 * back on the floor. Returns 0 while it walks, 2 when the way is blocked and 1
 * when there is no floor to stand on.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;
typedef struct MATRIX3 { float m[3][3]; } MATRIX3;
typedef struct CollSurfaceInfo CollSurfaceInfo;
typedef struct NavCollisionFloor NavCollisionFloor;

typedef struct NavCollisionParams {
    float accel;                    /* 0x00 */
    float decel;                    /* 0x04 */
    float jerk;                     /* 0x08 */
    char pad_0C[0xC];
    float speed;                    /* 0x18 */
} NavCollisionParams;

typedef struct NavCollision {
    MATRIX3 basis;                  /* 0x00 */
    VEC2 heading;                   /* 0x24 */
    char pad_2C[8];
    float speed;                    /* 0x34 */
    float accel;                    /* 0x38 */
    float fallSpeed;                /* 0x3C */
    int mode;                       /* 0x40 */
} NavCollision;

extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *rate, float accel, float decel, float jerk);
extern void VEC_MulMat3Vec2__FP4VEC3PC7MATRIX3PC4VEC2(VEC3 *out, const MATRIX3 *m, const VEC2 *v);
extern int func_L03_132C20(NavCollision *self, VEC3 *move, VEC3 *hit, VEC3 *normal, MATRIX4 *matrix, const NavCollisionParams *params, CollSurfaceInfo *info);
extern int func_L03_132E90(NavCollision *self, MATRIX4 *matrix, const VEC3 *target, const NavCollisionParams *params, int blocked, VEC3 *hit, VEC3 *normal);
extern int func_L03_1335C8(NavCollision *self, MATRIX4 *matrix, VEC3 *move, const NavCollisionParams *params);
extern int func_L03_133DC8(NavCollision *self, MATRIX4 *matrix, VEC3 *move, const NavCollisionParams *params, NavCollisionFloor *floor);

static __inline__ int IsGliding(const NavCollision *self)
{
    if (self->mode == 4)
        return 1;
    return 0;
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

int NavCollision_GoToPoint__FP12NavCollisionP7MATRIX4PC4VEC3PC18NavCollisionParamsP17NavCollisionFloor(NavCollision *self, MATRIX4 *matrix, const VEC3 *target, const NavCollisionParams *params, NavCollisionFloor *floor)
{
    VEC3 move;
    VEC3 hit;
    VEC3 normal;
    int blocked;
    int result = 0;

    if (self->mode == 3)
        self->mode = 2;
    else if (self->mode == 6)
        self->mode = 0;
    else if (self->mode == 5)
        self->mode = 1;
    if (!IsGliding(self))
        GU_AccelDescelFrameCorrect__FPffT0fff(&self->speed, params->speed, &self->accel, params->accel, params->decel, params->jerk);
    VEC_MulMat3Vec2__FP4VEC3PC7MATRIX3PC4VEC2(&move, &self->basis, &self->heading);
    Scale(&move, self->speed);
    if (self->mode == 2 || self->mode == 4) {
        move.y += self->fallSpeed;
        self->fallSpeed -= 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
    }
    blocked = func_L03_132C20(self, &move, &hit, &normal, matrix, params, 0);
    if (!IsGliding(self) && func_L03_132E90(self, matrix, target, params, blocked, &hit, &normal)) {
        if (self->mode == 0)
            result = func_L03_1335C8(self, matrix, &move, params) ? 0 : 2;
        else
            result = 2;
    }
    if (func_L03_133DC8(self, matrix, &move, params, floor))
        return result;
    return 1;
}
