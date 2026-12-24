/* Update__12PlayAnimTurnf -- 752 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the character in place while its animation plays, turns it towards the
 * target first when the configuration asks for it, and picks the next animation when
 * one ends. The height of the direction to the target is stored and then overwritten with zero,
 * as the original does.
 */

typedef struct Moby Moby;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MobyTypeInfo {
    char pad_00[0x28];
    void (*moved)(Moby *moby);              /* 0x28 */
} MobyTypeInfo;

typedef struct MobyType {
    char pad_00[0x10];
    MobyTypeInfo *info;                     /* 0x10 */
} MobyType;

struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    MobyType *type;                         /* 0x40 */
};

typedef struct SpringParams {
    float unk_00[3];
} SpringParams;

typedef struct TurnParams {
    char pad_00[0x0C];
    SpringParams spring;                    /* 0x0C */
} TurnParams;

typedef struct PlayAnimTurnConfig {
    const TurnParams *params;               /* 0x00 */
    int anim;                               /* 0x04 */
    int turnAnim;                           /* 0x08 */
    float duration;                         /* 0x0C */
    float facingCosine;                     /* 0x10 */
    unsigned char randomStart;              /* 0x14 */
    unsigned char timed;                    /* 0x15 */
    unsigned char turnFirst;                /* 0x16 */
} PlayAnimTurnConfig;

typedef struct PlayAnimTurnData {
    float x, z;                             /* 0x00 */
    float turnAngle;                        /* 0x08 */
    float turnSpeed;                        /* 0x0C */
    float time;                             /* 0x10 */
    unsigned char finished;                 /* 0x14 */
    unsigned char turnAgain;                /* 0x15 */
    unsigned char turned;                   /* 0x16 */
} PlayAnimTurnData;

typedef struct StateMachine {
    char pad_00[0x0C];
    PlayAnimTurnData *data;                 /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct State {
    void *unk_00;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
    const PlayAnimTurnConfig *config;       /* 0x0C */
} State;

extern float sqrtf(float x);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(Moby *matrix, float *angle, float *speed, const VEC3 *direction, const SpringParams *spring);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void CopyFlat(VEC4 *v, const PlayAnimTurnData *data)
{
    v->x = data->x;
    v->z = data->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 9.5367432e-07f)) {
        float length = sqrtf(square);
        float scale = 1.0f / length;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

void Update__12PlayAnimTurnf(State *self, float dt)
{
    Moby *moby = self->machine->moby;
    PlayAnimTurnData *data = self->machine->data;

    if (self->config->duration > 0.0f) {
        data->time += dt;
    }
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        if (self->config->timed) {
            if (self->config->turnFirst) {
                data->turned = 0;
                if (self->config->turnAnim != -1) {
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->turnAnim, 0.125f, 0, 1, 0.0f);
                }
            } else if (self->config->anim != -1) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.125f, 0, 1, 0.0f);
            }
        } else if (self->config->turnFirst && !data->turned) {
            data->turnAgain = 1;
        } else {
            data->finished = 1;
        }
    }
    CopyFlat(&moby->pos, data);
    if (moby->type->info->moved != 0) {
        moby->type->info->moved(moby);
    }
    if (self->config->turnFirst && !data->turned) {
        VEC3 direction;

        Sub(&direction, ENEMYTARGET_GetTargetPos__FUi(0), (VEC3 *)&moby->pos);
        direction.y = 0.0f;
        Normalize(&direction);
        GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &data->turnAngle, &data->turnSpeed, &direction, &self->config->params->spring);
        MOBY_Moved__FP4Moby(moby);
        if (direction.x * moby->forward.x + direction.z * moby->forward.z >= self->config->facingCosine) {
            data->turned = 1;
            if (self->config->anim != -1) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.125f, 0, 1, 0.0f);
            } else {
                data->finished = 1;
            }
        } else if (data->turnAgain) {
            data->turnAgain = 0;
            if (self->config->turnAnim != -1) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->turnAnim, 0.125f, 0, 1, 0.0f);
            }
        }
    }
}
