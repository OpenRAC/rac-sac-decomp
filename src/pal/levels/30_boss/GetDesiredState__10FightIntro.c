/* GetDesiredState__10FightIntro -- 1148 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the intro of the final fight. The camera first shows the boss; after a while it frames
 * the player instead, whose pose is then no longer held. After the same time again both
 * fighters are free, the camera goes back to its driver and the fight begins. The last
 * components of the right and forward axes are cleared twice, as in the retail. The height of
 * the point the camera aims at is stored and then replaced by the raised one before it is read,
 * also as in the retail.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x18];
    struct FinalBossState *state;           /* 0x58 */
    char pad_5C[0x8];
    int flags;                              /* 0x64 */
} Moby;

typedef struct State {
    int field_00;                           /* 0x00 */
    struct StateMachine *machine;           /* 0x04 */
    char pad_08[4];
} State;

typedef struct FinalBossState {
    char pad_00[0x20];
    State stateFight;                       /* 0x20 */
} FinalBossState;

/* The transient data of the intro. */
typedef struct FightIntroData {
    MATRIX4 camera;                         /* 0x00 */
    float time;                             /* 0x40 */
    unsigned char step;                     /* 0x44 */
} FightIntroData;

typedef struct StateMachine {
    char pad_00[0xC];
    FightIntroData *data;                   /* 0x0C */
    Moby *owner;                            /* 0x10 */
    char pad_14[0x1F0];
} StateMachine;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x850];
    StateMachine states;                    /* 0xAB4 */
    State stateIdle;                        /* 0xCB8 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const VEC3 G_UpVector;
extern const VEC3 D_L30_00298C18;
extern const float D_L30_0025D9AC;
extern float sqrtf(float x);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern float *CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *out, float *in, int id, void *arg);
extern float CAMERA_GetFarDepth__Fv(void);
extern void CAMERA_SetNearFarDepth__Fff(float near, float far);

static __inline__ void Copy3(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Subtract(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Completes an upright matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    m->forward.w = 0.0f;
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
}

/* Turns a matrix towards a point, keeping it upright. */
static __inline__ void LookAt(MATRIX4 *m, const VEC3 *target, const VEC3 *up)
{
    Subtract(&m->forward, target, &m->pos);
    Normalize(&m->forward);
    BuildBasis(m, up);
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

/* Places the camera of the intro at an offset in the space of a moby and aims it above the
 * moby's position. The pointer to the data is handed on by reference. */
static __inline__ void FrameMoby(FightIntroData *const *data, const Moby *moby, const VEC3 *offset, float height)
{
    MATRIX4 *camera = &(*data)->camera;
    VEC3 target;

    AddScaled(&camera->pos, &moby->matrix.pos, &moby->matrix.right, offset->x);
    AddScaled(&camera->pos, &camera->pos, &moby->matrix.up, offset->y);
    AddScaled(&camera->pos, &camera->pos, &moby->matrix.forward, offset->z);
    Copy3(&target, &moby->matrix.pos);
    target.y += height;
    LookAt(camera, &target, &G_UpVector);
}

State *GetDesiredState__10FightIntro(State *self)
{
    Moby *owner = self->machine->owner;
    FightIntroData *data = self->machine->data;
    FinalBossState *state = owner->state;

    CAMERA_SetNearFarDepth__Fff(D_L30_0025D9AC, CAMERA_GetFarDepth__Fv());
    if (data->step == 0) {
        data->time += 1.0f / 25.0f;
        if (data->time >= 1.6666666f) {
            Moby *hero = g_pActivePlayer->moby;

            FrameMoby(&data, hero, &D_L30_00298C18, 0.42f);
            SetAffine(&data->camera);
            hero->flags &= ~0x800;
            data->step = 1;
            data->time = 0.0f;
        }
    } else if (data->step == 1) {
        Moby *hero = g_pActivePlayer->moby;

        data->time += 1.0f / 25.0f;
        if (data->time >= 1.6666666f) {
            hero->flags &= ~0x800;
            owner->flags &= ~0x800;
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
                0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
            return &state->stateFight;
        }
    }
    return self;
}
