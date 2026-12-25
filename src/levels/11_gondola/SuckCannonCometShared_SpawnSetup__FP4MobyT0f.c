/* SuckCannonCometShared_SpawnSetup__FP4MobyT0f -- 1044 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a comet that the suck cannon just fired: its owner, flight direction,
 * speed, damage level and a random spin, and scales its axes to the small size
 * it starts with.  Returns the comet.
 */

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

typedef struct Moby Moby;

typedef struct {
    void *player;               /* 0x00 */
    Moby *owner;                /* 0x04 */
    float scale;                /* 0x08 */
    float fullScale;            /* 0x0C */
    VEC3 dir;                   /* 0x10 */
    float speed;                /* 0x1C */
    VEC3 axis;                  /* 0x20 */
    float spin;                 /* 0x2C */
    Moby *ignored[3];           /* 0x30 */
    unsigned int level;         /* 0x3C */
    unsigned char ghostFrames;  /* 0x40 */
    unsigned char age;          /* 0x41 */
    unsigned char canBounce;    /* 0x42 */
    unsigned char bounces;      /* 0x43 */
} CometVars;

struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 forward;               /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x18];
    CometVars *vars;            /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x8];
    float timer;                /* 0x70 */
};

typedef struct {
    char pad_00[0x5C];
    unsigned int level;         /* 0x5C */
} GadgetData;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void *MOBY_GetOwner__FPC4Moby(const Moby *moby);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);

static __inline__ void Copy3(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* A random number between two limits. */
static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656612873077392578125e-10f * range + low;
}

/* A random unit vector. */
static __inline__ void RandomDirection(VEC3 *out)
{
    float angle;
    float sine;
    float cosine;
    float radius;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.14159274f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f) {
        sine = -sine;
    }
    radius = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * radius;
    out->y = sine * radius;
}

static __inline__ void SetLength(VEC4 *v, float length)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lenSq < 9.5367431640625e-07f)) {
        float scale = length / sqrtf(lenSq);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

Moby *SuckCannonCometShared_SpawnSetup__FP4MobyT0f(Moby *source, Moby *comet, float fullScale)
{
    void *player;
    unsigned int level;
    CometVars *vars;
    unsigned int i;

    if (comet == 0) {
        return 0;
    }
    player = MOBY_GetOwner__FPC4Moby(source);
    level = GADGET_GetData__FUi(0x14)->level;
    vars = comet->vars;
    Copy3(&vars->dir, &comet->up);
    vars->player = player;
    vars->speed = 1.5f;
    vars->level = level;
    vars->owner = source;
    vars->fullScale = fullScale;
    vars->scale = 0.3f;
    vars->age = 0;
    vars->canBounce = 0;
    vars->bounces = 0;
    vars->ghostFrames = 0;
    for (i = 0; i < 3; i++) {
        vars->ignored[i] = 0;
    }
    vars->spin = RandomRange(0.5f, 0.7f);
    RandomDirection(&vars->axis);
    comet->timer = 0.0f;
    comet->flags |= 0x800;
    SetLength(&comet->up, vars->scale);
    SetLength(&comet->forward, vars->scale);
    SetLength(&comet->right, vars->scale);
    return comet;
}
