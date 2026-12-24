/* JackHat_NewEndDir__FP4MobyP4VEC2 -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the hat on to its next bounce and gives the flat direction towards the camera.
 * After the last bounce the hat is destroyed, in level 10 with damage to its target,
 * and 0 is returned. As in the retail, the camera matrix is null while the camera has
 * not been updated yet, and it is read without a test for that.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC2 { float x, y; } VEC2;

typedef struct Cubic { float a, b, c, d; } Cubic;
typedef struct Cubic3D { Cubic x, y, z; } Cubic3D;

/* What a thrown hat keeps. */
typedef struct JackHat {
    Cubic3D path;               /* 0x00 */
    VEC2 endStep;               /* 0x30 */
    char ribbon[0x1C];          /* 0x38 */
    struct Moby *target;        /* 0x54 */
    struct Moby *owner;         /* 0x58 */
    float height;               /* 0x5C */
    float field_60;             /* 0x60 */
    float speed;                /* 0x64 */
    float timeScale;            /* 0x68 */
    float field_6C;             /* 0x6C */
    int leadTime;               /* 0x70 */
    int sound;                  /* 0x74 */
    VEC3 axis;                  /* 0x78 */
    float rotation[4];          /* 0x84 */
    int life;                   /* 0x94 */
} JackHat;

struct Moby;

typedef struct MobyFuncs {
    char pad_00[0x10];
    int (*damage)(struct Moby *self, float amount, int type, int strength, const VEC3 *pos, const VEC3 *dir, struct Moby *source);   /* 0x10 */
} MobyFuncs;

typedef struct MobyType {
    char pad_00[0x10];
    const MobyFuncs *funcs;     /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x04];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0x0D];
    void *params;               /* 0x54 */
    JackHat *state;             /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

extern int G_levelId;
extern float D_L11_00284E48;
extern unsigned char g_cam_HasBeenUpdated;
extern float g_cam_worldMat[4][4];
extern const VEC3 G_AtVector;
extern float sqrtf(float x);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

typedef float (*CameraMatrix)[4];

static __inline__ CameraMatrix GetCameraMatrix(void) { return g_cam_HasBeenUpdated ? g_cam_worldMat : 0; }

/* Normalizes the direction, or takes the flat part of another one when it has no length. */
static __inline__ void NormalizeOr(VEC2 *v, const VEC3 *other)
{
    float lengthSq = v->x * v->x + v->y * v->y;

    if (lengthSq < 9.5367431640625e-07f) {
        v->x = other->x;
        v->y = other->z;
    } else {
        float inv = 1.0f / sqrtf(lengthSq);

        v->x = inv * v->x;
        v->y = inv * v->y;
    }
}

int JackHat_NewEndDir__FP4MobyP4VEC2(Moby *moby, VEC2 *out)
{
    JackHat *hat = moby->state;
    CameraMatrix camera;

    if (++moby->mode >= 4) {
        if (G_levelId == 10)
            hat->target->type->funcs->damage(hat->target, D_L11_00284E48, 1, 2, &moby->pos, 0, moby);
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        return 0;
    }
    moby->timer = 0.0f;
    camera = GetCameraMatrix();
    out->x = -camera[2][0];
    out->y = -camera[2][2];
    NormalizeOr(out, &G_AtVector);
    return 1;
}
