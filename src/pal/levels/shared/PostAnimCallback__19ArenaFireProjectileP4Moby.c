/* PostAnimCallback__19ArenaFireProjectileP4Moby -- 596 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Finds the muzzle position for the current target, leading a moving player for
 * three kinds of enemies, and runs the charge and fire events the animation raised.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float z;                        /* 0x04 */
} VEC2;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int hash;              /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
} Moby;

struct Predictor;
struct PredictorConstraints;

typedef struct PLAYER {
    char pad_000[0x2FC];
    char predictor[0x7B4];          /* 0x2FC */
    struct PredictorConstraints *constraints;   /* 0xAB0 */
} PLAYER;

typedef struct AnimEvents {
    char pad_00[8];
    unsigned int flags;             /* 0x08 */
} AnimEvents;

typedef struct StateMachine {
    char pad_00[0xC];
    AnimEvents *events;             /* 0x0C */
} StateMachine;

typedef struct ArenaFireConfig {
    char pad_00[0xC];
    float flightTime;               /* 0x0C */
    char pad_10[5];
    unsigned char joint;            /* 0x15 */
} ArenaFireConfig;

/* One virtual method that takes the muzzle position. */
typedef struct EventMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*call)(void *self, const VEC3 *position);     /* 0x04 */
} EventMethod;

typedef struct AimMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*call)(void *self, const VEC3 *target, VEC3 *position, unsigned int joint, int aim);  /* 0x04 */
} AimMethod;

typedef struct ArenaFireVtbl {
    char pad_00[0x60];
    AimMethod getFirePosition;      /* 0x60 */
    EventMethod fire;               /* 0x68 */
    EventMethod chargeStart;        /* 0x70 */
    EventMethod chargeUpdate;       /* 0x78 */
    EventMethod chargeStop;         /* 0x80 */
} ArenaFireVtbl;

typedef struct ArenaFireProjectile {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const ArenaFireVtbl *vtbl;      /* 0x08 */
    char pad_0C[8];
    const ArenaFireConfig *config;  /* 0x14 */
} ArenaFireProjectile;

extern PLAYER *g_pActivePlayer;
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern unsigned int fptoui(float x);
extern void Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(const struct Predictor *predictor, VEC2 *position,
    unsigned int frames, const struct PredictorConstraints *constraints);

#define CALL(object, method) (object)->vtbl->method.call((char *)(object) + (object)->vtbl->method.delta

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Number of prediction steps in a time. */
static __inline__ unsigned int GetFrameCount(float time)
{
    return fptoui(time / (0.6f * (1.0f / 50.0f)));
}

static __inline__ unsigned char LeadsTarget(const Moby *moby)
{
    unsigned int hash = moby->type->forms[moby->form].hash;
    return hash == 0xEBDE9250 || hash == 0x678A6238 || hash == 0x0E49420F;
}

void PostAnimCallback__19ArenaFireProjectileP4Moby(ArenaFireProjectile *self, Moby *moby)
{
    AnimEvents *events = self->machine->events;
    VEC3 position;

    if (!LeadsTarget(moby)) {
        const AimMethod *aim = &self->vtbl->getFirePosition;

        aim->call((char *)self + aim->delta, ENEMYTARGET_GetTargetPos__FUi(0), &position, self->config->joint, 1);
    } else {
        VEC3 target;
        VEC2 predicted;
        unsigned int frames;

        CopyVector(&target, ENEMYTARGET_GetTargetPos__FUi(0));
        frames = GetFrameCount(self->config->flightTime);
        Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints((struct Predictor *)g_pActivePlayer->predictor, &predicted,
            frames, g_pActivePlayer->constraints);
        target.x = predicted.x;
        target.z = predicted.z;
        CALL(self, getFirePosition), &target, &position, self->config->joint, 1);
    }
    if (events->flags & 4) {
        CALL(self, chargeStart), &position);
        events->flags &= ~4;
    }
    if (events->flags & 8) {
        CALL(self, chargeUpdate), &position);
        events->flags &= ~8;
    }
    if (events->flags & 0x10) {
        CALL(self, chargeStop), &position);
        events->flags &= ~0x10;
    }
    if (events->flags & 2) {
        CALL(self, fire), &position);
        events->flags &= ~2;
    }
}
