/* Launch_Update__FP6LaunchP7MATRIX4f -- 388 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a thrown object for one frame: turns it to face where it came from, lets it
 * fall and tells whether it has landed or dropped below the level.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct Launch {
    VEC4 velocity;                          /* 0x00 */
    float turnSpeed;                        /* 0x10 */
    float turnTime;                         /* 0x14 */
    float facing;                           /* 0x18: scale from velocity to facing direction */
} Launch;

typedef struct Sphere {
    VEC3 pos;                               /* 0x00 */
    float radius;                           /* 0x0C */
} Sphere;

typedef struct SpringParams SpringParams;

extern const SpringParams D_L01_0028FF80;   /* spring of the turn */
extern float D_L01_0024D194;                /* floor probe height, relative to the radius */
extern float D_L01_0024D190;                /* greatest fall per frame, relative to the radius */

extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *pos, float height, float *floor, int snap);
extern int GU_Fall__FP6SphereP4VEC3fii(Sphere *sphere, VEC4 *velocity, float gravity, int a, int b);
extern void GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *matrix, float *speed, float *time, const VEC3 *dir, const SpringParams *params);

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void GetPosition(VEC3 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void SetPosition(VEC4 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b < *a ? a : b;
}

static __inline__ float Highest(float a, float b)
{
    return *Max(&a, &b);
}

int Launch_Update__FP6LaunchP7MATRIX4f(Launch *self, MATRIX4 *matrix, float radius)
{
    VEC3 facing;
    Sphere sphere;
    int landed;

    Set(&facing, self->velocity.x * self->facing, 0.0f, self->velocity.z * self->facing);
    GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(matrix, &self->turnSpeed, &self->turnTime, &facing, &D_L01_0028FF80);
    GetPosition(&sphere.pos, &matrix->row[3]);
    landed = 0;
    if (self->velocity.y < 0.0f) {
        landed = GU_ClampToFloor__FP4VEC3fPfb(&sphere.pos, D_L01_0024D194 * radius, 0, 1) != 0;
    }
    if (!landed) {
        sphere.radius = radius;
        sphere.pos.y += radius;
        self->velocity.y = Highest(self->velocity.y, -(radius * D_L01_0024D190));
        landed = GU_Fall__FP6SphereP4VEC3fii(&sphere, &self->velocity, 96.0f * (1.0f / 50.0f) * (1.0f / 50.0f), 0x38, 0);
        sphere.pos.y -= radius;
    }
    SetPosition(&matrix->row[3], &sphere.pos);
    if (matrix->row[3].y < -10.0f) {
        return 1;
    }
    return landed;
}
