/* Drink_Update__FP4Mobyf -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the drink rolls: simulates it as a ball, or, once it rests, lets its spin die out;
 * then turns the object by the spin and counts its time.
 * The surface information filled by the simulation is not read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX3 {
    VEC4 row[3];
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct BALLPHYSICS_Body {
    unsigned char flags;                    /* 0x00, 4 = resting */
    char pad_01[0xF];
    VEC3 axis;                              /* 0x10 */
    float sine;                             /* 0x1C */
    float cosine;                           /* 0x20 */
} BALLPHYSICS_Body;

typedef struct BALLPHYSICS_Config {
    float field_00;                         /* 0x00 */
    float spinDamping;                      /* 0x04 */
} BALLPHYSICS_Config;

typedef struct CollSurfaceInfo {
    char data[0x20];
} CollSurfaceInfo;

typedef struct Moby {
    union {
        MATRIX4 matrix;                     /* 0x00 */
        struct {
            VEC4 row[3];
            VEC3 pos;                       /* 0x30 */
        } place;
    } m;
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0x12];
    BALLPHYSICS_Body *body;                 /* 0x58 */
    char pad_5C[0x14];
    float time;                             /* 0x70 */
} Moby;

struct BALLPHYSICS_Dispatcher;

extern struct BALLPHYSICS_Dispatcher g_Drink_physics;
extern BALLPHYSICS_Config D_L13_0025E700;
extern float sqrtf(float x);
extern void BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(
    BALLPHYSICS_Body *body, struct BALLPHYSICS_Dispatcher *dispatcher, VEC3 *pos, CollSurfaceInfo *surface,
    const BALLPHYSICS_Config *config, float radius, float gravity);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *in);
extern void VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX3 *in);
extern void MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(MATRIX3 *out, const MATRIX3 *in, int op,
    float x, float y, float z, float sine, float cosine);

/* Brings the rotation of each step closer to none. */
static __inline__ void DampSpin(BALLPHYSICS_Body *body, float amount)
{
    float cosine = body->cosine * amount + (1.0f - amount);
    float sine = body->sine * amount;
    float length = sqrtf(cosine * cosine + sine * sine);
    float scale = 1.0f / length;

    body->cosine = cosine * scale;
    body->sine = sine * scale;
}

static __inline__ void Simulate(BALLPHYSICS_Body *body, struct BALLPHYSICS_Dispatcher *dispatcher, VEC3 *pos, CollSurfaceInfo *surface,
    const BALLPHYSICS_Config *config, float radius, float gravity)
{
    if (body->flags & 4) {
        DampSpin(body, config->spinDamping);
    } else {
        BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(
            body, dispatcher, pos, surface, config, radius, gravity);
    }
}

static __inline__ void RotateAxis(MATRIX3 *rotation, const VEC3 *axis, float sine, float cosine)
{
    MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(rotation, rotation, 0, axis->x, axis->y, axis->z, sine, cosine);
}

void Drink_Update__FP4Mobyf(Moby *moby, float dt)
{
    if (moby->mode == 1) {
        BALLPHYSICS_Body *body = moby->body;
        CollSurfaceInfo surface;
        MATRIX3 rotation;

        Simulate(body, &g_Drink_physics, &moby->m.place.pos, &surface, &D_L13_0025E700, 0.17f, 70.0f);
        VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&rotation, &moby->m.matrix);
        RotateAxis(&rotation, &body->axis, body->sine, body->cosine);
        VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(&moby->m.matrix, &rotation);
        moby->time += dt;
    }
}
