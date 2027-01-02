/* BOLTACTOR_ActorUpdate__FP12ACTOR_Troupe -- 4108 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the bolts of a troupe. A bolt first moves with the moby that it lies
 * on, and falls again when that moby is gone. A flying bolt is simulated until
 * it settles, a settling one turns upright, a resting one spins and shines when
 * the camera is near, and one in the reach of a magnet flies faster and faster
 * to its target. A bolt that arrives gives its value to the player or to the
 * magnet that pulled it, one that is too far from its target always to the
 * player; it is then removed and the last bolt takes its place. A bolt that goes
 * to the player is worth four times as much in replay mode, one that a magnet
 * takes is not. One collecting sound is played for each update at most. In every
 * update the axes of one more bolt are made orthogonal again. The retail code
 * also moves a resting bolt with its moby a second time, draws a random number of
 * which only the value 2 can result for the trail, and copies the forward vector
 * of the checked bolt onto itself, of which only the first component is left in
 * the retail instructions. The null test of a bolt that is removed, which always
 * passes, is in the retail code too.
 */

typedef struct Bool8 {
    unsigned char value;
} Bool8;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                      /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 fwd;                       /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MATRIX3 {
    VEC3 up;                        /* 0x00 */
    VEC3 left;                      /* 0x0C */
    VEC3 forward;                   /* 0x18 */
} MATRIX3;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x24];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct BALLPHYSICS_Dispatcher {
    char pad_00[0x2C];
} BALLPHYSICS_Dispatcher;

typedef struct BALLPHYSICS_Config {
    float gravity;                  /* 0x00 */
    float spinDamping;              /* 0x04 */
} BALLPHYSICS_Config;

typedef struct BALLPHYSICS_Body {
    unsigned char flags;            /* 0x00 */
    unsigned char settled;          /* 0x01 */
    char pad_02[0xE];
    VEC3 axis;                      /* 0x10 */
    float sine;                     /* 0x1C */
    float cosine;                   /* 0x20 */
    float timer;                    /* 0x24 */
    char pad_28[0x10];
    float life;                     /* 0x38 */
} BALLPHYSICS_Body;

typedef struct BALLPHYSICS_Bouncer {
    float speed;                    /* 0x00 */
    VEC3 axis;                      /* 0x04 */
    float sine;                     /* 0x10 */
    float cosine;                   /* 0x14 */
    float timer;                    /* 0x18 */
} BALLPHYSICS_Bouncer;

typedef struct CollSurfaceInfo {
    char pad_00[0xC];
    unsigned short flags;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct BoltObjectVtbl {
    char pad_00[0x10];
    short delta;                    /* 0x10 */
    short index;                    /* 0x12 */
    void (*release)(void *self);    /* 0x14 */
} BoltObjectVtbl;

typedef struct BoltObject {
    char pad_00[0xC];
    BoltObjectVtbl *vtbl;           /* 0x0C */
} BoltObject;

typedef struct SettleState {
    BALLPHYSICS_Bouncer bouncer;    /* 0x00 */
    float targetX;                  /* 0x1C */
    float targetZ;                  /* 0x20 */
    float blend;                    /* 0x24 */
} SettleState;

typedef struct RestState {
    float spin;                     /* 0x00 */
    int shineTimer;                 /* 0x04 */
    int cellX;                      /* 0x08 */
    int cellZ;                      /* 0x0C */
    int handle;                     /* 0x10 */
} RestState;

typedef struct MagnetState {
    VEC3 dir;                       /* 0x00 */
    float speed;                    /* 0x0C */
    float progress;                 /* 0x10 */
    int trailTimer;                 /* 0x14 */
} MagnetState;

typedef struct BOLTACTOR_Actor {
    char pad_00[0x10];
    BoltObject *object;             /* 0x10 */
    unsigned short state;           /* 0x14 */
    unsigned short form;            /* 0x16 */
    MATRIX3 matrix;                 /* 0x18 */
    VEC3 pos;                       /* 0x3C */
    float distance;                 /* 0x48 */
    unsigned char magnet;           /* 0x4C */
    char pad_4D[3];
    Moby *parent;                   /* 0x50 */
    VEC3 local;                     /* 0x54 */
    union {
        BALLPHYSICS_Body body;
        SettleState settle;
        RestState rest;
        MagnetState pull;
    } u;                            /* 0x60 */
} BOLTACTOR_Actor;

typedef struct ActorBlock {
    struct ActorBlock *next;        /* 0x00 */
    char pad_04[8];
    BOLTACTOR_Actor *actors;        /* 0x0C */
    int count;                      /* 0x10 */
} ActorBlock;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ActorBlock *blocks;             /* 0x08 */
    char pad_0C[0xC];
    int count;                      /* 0x18 */
} ACTOR_Troupe;

typedef struct FormInfo {
    int model;                      /* 0x00 */
    int bolts;                      /* 0x04 */
    float radius;                   /* 0x08 */
    char pad_0C[0x20];
} FormInfo;

typedef struct BoltMagnet {
    VEC3 pos;                       /* 0x00 */
    char pad_0C[0x10];
    int bolts;                      /* 0x1C */
    char pad_20[8];
} BoltMagnet;

/* The table of the magnets once more, seen from the destination of each magnet. */
typedef struct BoltTarget {
    VEC3 pos;                       /* 0x00 */
    char pad_0C[0x1C];
} BoltTarget;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char c[8];
} SOUND_ASSET_HANDLE;

typedef struct BoltGlobals {
    SOUND_ASSET_HANDLE sounds[5];   /* 0x0000 */
    char pad_0028[0x54 - 0x28];
    BALLPHYSICS_Dispatcher dispatcher; /* 0x0054 */
    char pad_0080[0x280 - 0x80];
    int shineSystem;                /* 0x0280 */
    int trailSystem;                /* 0x0284 */
    unsigned char magnetCount;      /* 0x0288 */
    char pad_0289[0x298 - 0x289];
    float magnetRadius2;            /* 0x0298 */
    float collectRadius2;           /* 0x029C */
    float targetHeight;             /* 0x02A0 */
    unsigned char gridDirty;        /* 0x02A4 */
} BoltGlobals;

typedef struct CheckCounter {
    int index;
} CheckCounter;

typedef struct GENPAR_PointVolume {
    VEC3 center;                    /* 0x00 */
} GENPAR_PointVolume;

typedef struct GENPAR_BoltShineConfig GENPAR_BoltShineConfig;
typedef struct GENPAR_BoltTrailConfig GENPAR_BoltTrailConfig;
extern BoltGlobals g_boltActor;
extern FormInfo D_L01_002AAAA8[];
extern const VEC3 D_L01_002AAA88;
extern CheckCounter D_L01_0026B324;
extern const BALLPHYSICS_Config D_L01_0026B288;
extern const GENPAR_BoltShineConfig D_L01_0026B2E0;
extern const GENPAR_BoltTrailConfig D_L01_0026B2F0;
extern float D_L01_003AAD40;
extern float D_L01_003AAD44;
extern float D_L01_003AAD48;
extern float D_L01_003AAD4C;
extern float D_L01_003AAD5C;
extern float D_L01_003AAD60;
extern const BoltTarget D_L01_003B171C[];
extern BoltMagnet D_L01_003B1738[];
extern PLAYER *g_pActivePlayer;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const VEC3 G_ZeroVector;
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float floorf(float x);
extern void BALLPHYSICS_DispatcherPreUpdate__FP22BALLPHYSICS_Dispatcher(BALLPHYSICS_Dispatcher *self);
extern void BALLPHYSICS_DispatcherPostUpdate__FP22BALLPHYSICS_Dispatcher(BALLPHYSICS_Dispatcher *self);

extern void BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(
    BALLPHYSICS_Body *body, BALLPHYSICS_Dispatcher *dispatcher, VEC3 *pos, CollSurfaceInfo *surface,
    const BALLPHYSICS_Config *config, float a, float b);

extern int BALLPHYSICS_BouncerUpdate__FP19BALLPHYSICS_BouncerP4VEC3PC18BALLPHYSICS_Config(
    BALLPHYSICS_Bouncer *bouncer, VEC3 *pos, const BALLPHYSICS_Config *config);

extern void MU_RandSeedDirectionVec3__FP4VEC3ff(VEC3 *out, float a, float b);
extern void BOLTACTOR_StateSimulateEnter__FP15BOLTACTOR_ActorPC4VEC3T1ff(BOLTACTOR_Actor *self, const VEC3 *velocity, const VEC3 *axis, float s, float c);
extern void BOLTACTOR_StateSettleEnter__FP15BOLTACTOR_Actor(BOLTACTOR_Actor *self);
extern void BOLTACTOR_StateRestEnter__FP15BOLTACTOR_ActorffPC4VEC3T3(BOLTACTOR_Actor *self, float x, float z, const VEC3 *hint, const VEC3 *otherHint);
extern void BOLTACTOR_StateMagnetEnter__FP15BOLTACTOR_Actor(BOLTACTOR_Actor *self);
extern int BOLTACTOR_DetectMagnet__FPUcPC4VEC3(unsigned char *magnet, const VEC3 *pos);
extern void BOLTACTOR_GridCleanAbandoned__Fv(void);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix, const VEC3 *v);
extern void VEC_MulInvertMat4x3Vec3__FP4VEC3PC7MATRIX4PC4VEC325HintUniformOrthogonalEnum(VEC3 *out, const MATRIX4 *matrix, const VEC3 *v, int hint);

extern void MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(MATRIX3 *out, const MATRIX3 *m, int op,
                                                                       float x, float y, float z, float s, float c);

extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *up, VEC3 *left, const VEC3 *forward, const VEC3 *hint, const VEC3 *otherHint);
extern void RightMulRotateAxisXInternal__FP4VEC3N20PC4VEC3N23ff(VEC3 *a, VEC3 *b, VEC3 *c, const VEC3 *d, const VEC3 *e, const VEC3 *f, float s, float t);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void PLAYER_GrantBolts__Fi(int n);

extern unsigned int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int unused, float a, float b, float c);

extern void GENPAR_BoltShineEmit__FiPC22GENPAR_BoltShineConfigPC18GENPAR_PointVolumeiff(int system, const GENPAR_BoltShineConfig *config, const GENPAR_PointVolume *volume, int count, float time, float timeStep);
extern void GENPAR_BoltTrailEmit__FiPC22GENPAR_BoltTrailConfigPC18GENPAR_PointVolumePC4VEC3iff(int system, const GENPAR_BoltTrailConfig *config, const GENPAR_PointVolume *volume, const VEC3 *velocity, int count, float time, float timeStep);

/* Sine of an angle whose cosine is known. */
static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

/* Bolts the player gets for a form: four times as many in replay mode. */
static __inline__ int FormBolts(const FormInfo *info)
{
    return GLOBALVARS_IsInReplayMode__Fv() ? info->bolts * 4 : info->bolts;
}

static __inline__ int IsHidden(unsigned int flags)
{
    return !(flags & 1);
}

/* Whether a moby can no longer carry a bolt. */
static __inline__ unsigned char IsGone(const Moby *moby)
{
    unsigned int flags = moby->flags;
    Bool8 gone;

    gone.value = 0;
    if ((flags & 0x2E) || IsHidden(flags))
        gone.value = 1;
    return gone.value;
}

/* Starts a bolt falling again after its support is gone. */
static __inline__ void StartFalling(BOLTACTOR_Actor *actor)
{
    VEC3 axis;
    float r0 = rand();
    float r1 = rand();
    float r2 = rand();
    float range = 3.6f * (1.0f / 50.0f) - 3.6f / 3.0f * (1.0f / 50.0f);
    float angle, s, c;

    MU_RandSeedDirectionVec3__FP4VEC3ff(&axis, r0, r1);
    angle = r2 * (1.0f / 2147483648.0f) * range + 3.6f / 3.0f * (1.0f / 50.0f);
    c = cosf(angle);
    s = SineFromCosine(angle, c);
    BOLTACTOR_StateSimulateEnter__FP15BOLTACTOR_ActorPC4VEC3T1ff(actor, &D_L01_002AAA88, &axis, s, c);
}

/* Takes the moby away from a bolt that lay on it. */
static __inline__ void Detach(BOLTACTOR_Actor *actor)
{
    actor->parent = 0;
    switch (actor->state) {
    case 0:
        actor->u.body.timer = 0.0f;
        actor->u.body.flags = 0;
        actor->u.body.settled = 0;
        break;
    case 1:
    case 2:
        StartFalling(actor);
        break;
    }
}

/* Moves a bolt with the moby that it lies on. */
static __inline__ void FollowParent(BOLTACTOR_Actor *actor)
{
    if (actor->parent != 0) {
        if (IsGone(actor->parent))
            Detach(actor);
        else
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&actor->pos, &actor->parent->matrix, &actor->local);
    }
}

/* Keeps the place of a bolt in the space of the moby that it lies on. */
static __inline__ void StoreLocalPos(BOLTACTOR_Actor *actor)
{
    if (actor->parent != 0)
        VEC_MulInvertMat4x3Vec3__FP4VEC3PC7MATRIX4PC4VEC325HintUniformOrthogonalEnum(&actor->local, &actor->parent->matrix, &actor->pos, 0);
}

/* Slows the spin of a body by moving its rotation towards none. */
static __inline__ void DampSpin(float *sine, float *cosine, float damping)
{
    float c = *cosine * damping + (1.0f - damping);
    float s = *sine * damping;
    float scale = 1.0f / sqrtf(c * c + s * s);

    *cosine = c * scale;
    *sine = s * scale;
}

/* Moves a body that flies, and only slows the spin of one that rests. */
static __inline__ void UpdateBody(BALLPHYSICS_Body *body, BALLPHYSICS_Dispatcher *dispatcher, VEC3 *pos,
                                  CollSurfaceInfo *surface, const BALLPHYSICS_Config *config, float radius, float life)
{
    if (body->flags & 4)
        DampSpin(&body->sine, &body->cosine, config->spinDamping);
    else
        BALLPHYSICS_BodySimulate__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherP4VEC3P15CollSurfaceInfoPC18BALLPHYSICS_Configff(
            body, dispatcher, pos, surface, config, radius, life);
}

static __inline__ void RotateAroundAxis(MATRIX3 *matrix, const VEC3 *axis, float sine, float cosine)
{
    MatrixMul__FP7MATRIX3PC7MATRIX322MatrixOpRotateAxisEnumfffff(matrix, matrix, 0, axis->x, axis->y, axis->z, sine,
                                                                cosine);
}

static __inline__ void RotateBouncer(MATRIX3 *matrix, const BALLPHYSICS_Bouncer *bouncer)
{
    RotateAroundAxis(matrix, &bouncer->axis, bouncer->sine, bouncer->cosine);
}

static __inline__ int HasHit(const CollSurfaceInfo *surface)
{
    return surface->type != -1;
}

/* Whether a bolt that hits the surface goes to its target at once. */
static __inline__ unsigned char IsDeadly(const CollSurfaceInfo *surface)
{
    if (surface->flags & 8)
        return 1;
    return 0;
}

/* Position of the player, or the destination of a magnet when one is given. */
static __inline__ const VEC3 *GetTargetPos(int target)
{
    if (target == 0)
        return &g_pActivePlayer->pos;
    return &D_L01_003B171C[target].pos;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    Scale(out, v, 1.0f / sqrtf(Dot(v, v)));
}

/* Normalizes a vector; tells whether it had a length. */
static __inline__ unsigned char TryNormalize(VEC3 *out, const VEC3 *v)
{
    float lengthSquared = Dot(v, v);

    if (lengthSquared < 9.5367432e-07f)
        return 0;
    Scale(out, v, 1.0f / sqrtf(lengthSquared));
    return 1;
}

/* The smaller of two numbers. */
static __inline__ float Min(float a, float b)
{
    return (b + a - __builtin_fabsf(a - b)) * 0.5f;
}

/* Starts and ends slowly between 0 and 1. */
static __inline__ float EaseInOut(float t)
{
    if (t < 0.5f)
        return (t + t) * t;
    t = 1.0f - t;
    return 1.0f - (t + t) * t;
}

/* Picks -1 or 1. */
static __inline__ float RandomSign(void)
{
    return floorf((float)rand() * (1.0f / 2147483648.0f) + 0.5f) * 2.0f - 1.0f;
}

/* Matrix of the camera, or none before its first update. */
static __inline__ const MATRIX4 *GetCamera(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

/* Releases the object of an actor. */
static __inline__ void DestroyActor(BOLTACTOR_Actor *actor)
{
    if (actor != 0 && actor->object != 0) {
        BoltObject *object = actor->object;

        object->vtbl->release((char *)object + object->vtbl->delta);
        actor->object = 0;
    }
}

/* Turns the three axes of a matrix around the vertical. */
static __inline__ void RotateRowsY(MATRIX3 *out, const MATRIX3 *m, float s, float c)
{
    float x0 = m->up.x;
    float z0 = m->up.z;
    float x1 = m->left.x;
    float z1 = m->left.z;
    float x2 = m->forward.x;
    float z2 = m->forward.z;

    out->up.x = x0 * c + z0 * s;
    out->up.z = z0 * c - x0 * s;
    out->left.x = x1 * c + z1 * s;
    out->left.z = z1 * c - x1 * s;
    out->forward.x = x2 * c + z2 * s;
    out->forward.z = z2 * c - x2 * s;
}

/* Turns two vectors in the plane that they span. */
static __inline__ void RotatePair(VEC3 *a, VEC3 *b, float s, float c)
{
    float ax = a->x, ay = a->y, az = a->z;
    float bx = b->x, by = b->y, bz = b->z;

    a->x = c * ax + s * bx;
    a->y = c * ay + s * by;
    a->z = c * az + s * bz;
    b->x = c * bx - s * ax;
    b->y = c * by - s * ay;
    b->z = c * bz - s * az;
}

void BOLTACTOR_ActorUpdate__FP12ACTOR_Troupe(ACTOR_Troupe *troupe)
{
    int canPlaySound = 1;
    int check;
    ActorBlock *block;

    BALLPHYSICS_DispatcherPreUpdate__FP22BALLPHYSICS_Dispatcher(&g_boltActor.dispatcher);
    check = D_L01_0026B324.index++;
    if (D_L01_0026B324.index >= troupe->count)
        D_L01_0026B324.index = 0;
    for (block = troupe->blocks; block != 0; block = block->next) {
        BOLTACTOR_Actor *actor = block->actors;
        BOLTACTOR_Actor *end = actor + block->count;
        int count;

        do {
            float maxSpeed = 20.4f * (1.0f / 50.0f);
            const FormInfo *form = &D_L01_002AAAA8[actor->form];

            FollowParent(actor);
            switch (actor->state) {
            case 0: {
                CollSurfaceInfo surface;
                BALLPHYSICS_Dispatcher *dispatcher = &g_boltActor.dispatcher;
                BALLPHYSICS_Body *body = &actor->u.body;
                float life = body->life - 1.0f;
                int flags;

                surface.type = -1;
                surface.flags = 0;
                UpdateBody(body, dispatcher, &actor->pos, &surface, &D_L01_0026B288, form->radius, life);
                RotateAroundAxis(&actor->matrix, &actor->u.body.axis, body->sine, body->cosine);
                if (surface.type == 2)
                    actor->parent = surface.moby;
                else if (HasHit(&surface))
                    actor->parent = 0;
                StoreLocalPos(actor);
                flags = actor->u.body.flags;
                if ((flags & 1) || life <= 1.0f || IsDeadly(&surface)
                    || ((flags & 0x20) && BOLTACTOR_DetectMagnet__FPUcPC4VEC3(&actor->magnet, &actor->pos)))
                    BOLTACTOR_StateMagnetEnter__FP15BOLTACTOR_Actor(actor);
                else if (flags & 6)
                    BOLTACTOR_StateSettleEnter__FP15BOLTACTOR_Actor(actor);
                else if (flags & 0x10)
                    actor->u.body.life = 50.0f;
                else
                    actor->u.body.life = life;
                break;
            }
            case 1: {
                int moving = BALLPHYSICS_BouncerUpdate__FP19BALLPHYSICS_BouncerP4VEC3PC18BALLPHYSICS_Config(&actor->u.settle.bouncer, &actor->pos, &D_L01_0026B288);

                StoreLocalPos(actor);
                if (BOLTACTOR_DetectMagnet__FPUcPC4VEC3(&actor->magnet, &actor->pos)) {
                    BOLTACTOR_StateMagnetEnter__FP15BOLTACTOR_Actor(actor);
                } else {
                    float blend = actor->u.settle.blend + 4.0f * (1.0f / 50.0f);

                    if (blend < 1.0f) {
                        VEC3 dir;
                        float rest;

                        RotateBouncer(&actor->matrix, &actor->u.settle.bouncer);
                        actor->u.settle.blend = blend;
                        rest = 1.0f - blend;
                        dir.x = actor->matrix.forward.x * rest + actor->u.settle.targetX * blend;
                        dir.y = actor->matrix.forward.y * rest;
                        dir.z = actor->matrix.forward.z * rest + actor->u.settle.targetZ * blend;
                        if (TryNormalize(&dir, &dir)) {
                            VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&actor->matrix.up, &actor->matrix.left, &dir, &actor->matrix.left, &actor->matrix.up);
                            Copy(&actor->matrix.forward, &dir);
                        }
                    } else if (!moving) {
                        BOLTACTOR_StateRestEnter__FP15BOLTACTOR_ActorffPC4VEC3T3(actor, actor->u.settle.targetX, actor->u.settle.targetZ, &actor->matrix.left, &actor->matrix.up);
                    }
                }
                break;
            }
            case 2: {
                FollowParent(actor);
                if (actor->distance < 35.0f) {
                    float spin = actor->u.rest.spin;
                    float sine = D_L01_003AAD40 * spin;
                    float tiltSine = D_L01_003AAD48 * spin;
                    float cosine = D_L01_003AAD44;
                    float tiltCosine = D_L01_003AAD4C;
                    float oldX = actor->matrix.forward.x;
                    float oldZ = actor->matrix.forward.z;
                    int timer;

                    RotatePair(&actor->matrix.up, &actor->matrix.left, tiltSine, tiltCosine);
                    RotateRowsY(&actor->matrix, &actor->matrix, sine, cosine);
                    actor->pos.x += (actor->matrix.forward.x - oldX) * -0.3f;
                    actor->pos.z += (actor->matrix.forward.z - oldZ) * -0.3f;
                    timer = actor->u.rest.shineTimer - 1;
                    if (timer != 0) {
                        actor->u.rest.shineTimer = timer;
                    } else {
                        const MATRIX4 *camera;

                        actor->u.rest.shineTimer = (rand() & 0x7F) + 0xE0;
                        camera = GetCamera();
                        if (camera != 0) {
                            float x = actor->pos.x;
                            float z = actor->pos.z;
                            float forwardX = actor->matrix.forward.x;
                            float forwardZ = actor->matrix.forward.z;

                            if (forwardX * (camera->pos.x - x) + forwardZ * (camera->pos.z - z) < 0.0f) {
                                GENPAR_PointVolume volume;

                                volume.center.x = x + forwardX * -0.1f;
                                volume.center.y = actor->pos.y;
                                volume.center.z = z + forwardZ * -0.1f;
                                GENPAR_BoltShineEmit__FiPC22GENPAR_BoltShineConfigPC18GENPAR_PointVolumeiff(g_boltActor.shineSystem, &D_L01_0026B2E0, &volume, 1, 0.0f, 0.0f);
                            }
                        }
                    }
                    if (BOLTACTOR_DetectMagnet__FPUcPC4VEC3(&actor->magnet, &actor->pos))
                        BOLTACTOR_StateMagnetEnter__FP15BOLTACTOR_Actor(actor);
                }
                break;
            }
            case 3: {
                const VEC3 *target = GetTargetPos(actor->magnet);
                float progress = actor->u.pull.progress + (1.0f / 50.0f);
                float speed = Min(maxSpeed, actor->u.pull.speed + 216.0f * (1.0f / 50.0f) * (1.0f / 50.0f));
                float goalX = target->x;
                float goalY = target->y + g_boltActor.targetHeight;
                float goalZ = target->z;
                float dirX = actor->u.pull.dir.x;
                float dirY = actor->u.pull.dir.y;
                float dirZ = actor->u.pull.dir.z;
                float movedX = actor->pos.x + dirX * speed;
                float movedY = actor->pos.y + dirY * speed;
                float movedZ = actor->pos.z + dirZ * speed;
                float t = EaseInOut(progress);
                float rest = 1.0f - t;
                float nextX = movedX * rest + goalX * t;
                float nextY = movedY * rest + goalY * t;
                float nextZ = movedZ * rest + goalZ * t;
                float dx = goalX - nextX;
                float dy = goalY - nextY;
                float dz = goalZ - nextZ;
                float distance2 = dx * dx + dy * dy + dz * dz;
                float inverse;
                int timer;

                if (distance2 < g_boltActor.collectRadius2) {
                    if (actor->magnet != 0)
                        D_L01_003B1738[actor->magnet - 1].bolts += form->bolts;
                    else
                        PLAYER_GrantBolts__Fi(FormBolts(form));
                    if (canPlaySound) {
                        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&g_boltActor.sounds[actor->form], &actor->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                        canPlaySound = 0;
                    }
                    goto remove;
                }
                if (distance2 > 1024.0f) {
                    PLAYER_GrantBolts__Fi(FormBolts(form));
                    goto remove;
                }
                actor->u.pull.progress = progress;
                actor->u.pull.speed = speed;
                inverse = 1.0f / sqrtf(distance2);
                Set(&actor->u.pull.dir, dirX * 0.88f + dx * inverse * 0.12f, dirY * 0.88f + dy * inverse * 0.12f,
                    dirZ * 0.88f + dz * inverse * 0.12f);
                RightMulRotateAxisXInternal__FP4VEC3N20PC4VEC3N23ff(&actor->matrix.up, &actor->matrix.left, &actor->matrix.forward, &actor->matrix.up, &actor->matrix.left, &actor->matrix.forward, D_L01_003AAD5C, D_L01_003AAD60);
                Set(&actor->pos, nextX, nextY, nextZ);
                timer = actor->u.pull.trailTimer - 1;
                if (timer != 0) {
                    actor->u.pull.trailTimer = timer;
                } else {
                    GENPAR_PointVolume volume;

                    actor->u.pull.trailTimer = rand() % 1 + 2;
                    volume.center = actor->pos;
                    volume.center.y += RandomSign() * 0.18f;
                    GENPAR_BoltTrailEmit__FiPC22GENPAR_BoltTrailConfigPC18GENPAR_PointVolumePC4VEC3iff(g_boltActor.trailSystem, &D_L01_0026B2F0, &volume, &G_ZeroVector, 1, 0.0f, 0.0f);
                }
                break;
            }
            }
            actor++;
            continue;
        remove:
            DestroyActor(actor);
            end--;
            *actor = *end;
        } while (actor != end);
        count = end - block->actors;
        block->count = count;
        if (check < count) {
            BOLTACTOR_Actor *checked = &block->actors[check];

            if (checked->state == 2)
                checked->matrix.forward.y = 0.0f;
            Normalize(&checked->matrix.forward, &checked->matrix.forward);
            VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&checked->matrix.up, &checked->matrix.left, &checked->matrix.forward, &checked->matrix.left, &checked->matrix.up);
            Copy(&checked->matrix.forward, &checked->matrix.forward);
            check += 0xFFFF;
        }
        check -= count;
    }
    BALLPHYSICS_DispatcherPostUpdate__FP22BALLPHYSICS_Dispatcher(&g_boltActor.dispatcher);
    if (g_boltActor.gridDirty)
        BOLTACTOR_GridCleanAbandoned__Fv();
}
