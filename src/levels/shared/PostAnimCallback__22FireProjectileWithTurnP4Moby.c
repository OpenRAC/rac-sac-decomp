/* PostAnimCallback__22FireProjectileWithTurnP4Moby -- 632 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the point to aim at, ahead of the player when the attack predicts his way, turns
 * the moby towards it and runs the charge and fire events that became due in this frame.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct MobySub {
    char pad_00[0x10];
    float speed;                            /* 0x10 */
} MobySub;

typedef struct Moby {
    float right[4];                         /* 0x00 */
    float up[4];                            /* 0x10 */
    float forward[4];                       /* 0x20 */
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0xC];
    MobySub *sub;                           /* 0x48 */
} Moby;

typedef struct SpringParams {
    float unk_00, unk_04;
} SpringParams;

typedef struct TurnSettings {
    char pad_00[0xC];
    SpringParams spring;                    /* 0x0C */
} TurnSettings;

typedef struct FireProjectileWithTurnConfig {
    int aimAnim;                            /* 0x00 */
    int chargeAnim;                         /* 0x04 */
    unsigned char chargeTimed;              /* 0x08 */
    int fireAnim;                           /* 0x0C */
    int recoverAnim;                        /* 0x10 */
    unsigned char shotCount;                /* 0x14 */
    const float *shotTimes;                 /* 0x18 */
    int turnAnim;                           /* 0x1C */
    const TurnSettings *turn;               /* 0x20 */
    VEC3 firePos;                           /* 0x24 */
    int bone;                               /* 0x30 */
    float aimSpeed;                         /* 0x34 */
    float chargeSpeed;                      /* 0x38 */
    float fireSpeed;                        /* 0x3C */
    float recoverSpeed;                     /* 0x40 */
    float projectileSpeed;                  /* 0x44 */
    float minLead;                          /* 0x48 */
    float maxLead;                          /* 0x4C */
} FireProjectileWithTurnConfig;

typedef struct FireProjectileWithTurnParams {
    float chargeTime;                       /* 0x00 */
    float delay;                            /* 0x04 */
    float maxDistance;                      /* 0x08 */
    float minDistance;                      /* 0x0C */
    unsigned char repeatCount;              /* 0x10 */
    unsigned char turnFirst;                /* 0x11 */
    unsigned char turnWhileAiming;          /* 0x12 */
    unsigned char turnWhileFiring;          /* 0x13 */
    float facingCos;                        /* 0x14 */
    unsigned char predict;                  /* 0x18 */
} FireProjectileWithTurnParams;

typedef struct FireProjectileWithTurnData {
    float timer;                            /* 0x00 */
    unsigned char substate;                 /* 0x04 */
    unsigned char shot;                     /* 0x05 */
    unsigned int flags;                     /* 0x08 */
    unsigned char done;                     /* 0x0C */
    VEC2 turnVelocity;                      /* 0x10 */
    unsigned char facing;                   /* 0x18 */
} FireProjectileWithTurnData;

typedef struct StateMachine {
    int unk_00;                             /* 0x00 */
    struct FireProjectileWithTurn *current; /* 0x04 */
    int unk_08;                             /* 0x08 */
    FireProjectileWithTurnData *data;       /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct FireProjectileWithTurn {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const struct FireVTable *vtable;        /* 0x08 */
    const FireProjectileWithTurnConfig *config; /* 0x0C */
    const FireProjectileWithTurnParams *params; /* 0x10 */
    float delay;                            /* 0x14 */
} FireProjectileWithTurn;

/* One entry of a virtual table: the offset of the object, then the method. */
typedef struct StateMethod {
    short delta;
    short index;
    void (*call)(void *self);
} StateMethod;

typedef struct FireMethod {
    short delta;
    short index;
    void (*call)(void *self, const VEC3 *pos, const VEC3 *dir);
} FireMethod;

typedef struct FireVTable {
    StateMethod unk_00[4];                  /* 0x00 */
    StateMethod begin;                      /* 0x20 */
    StateMethod unk_28[4];                  /* 0x28 */
    StateMethod end;                        /* 0x48 */
    StateMethod unk_50[5];                  /* 0x50 */
    FireMethod fire;                        /* 0x78 */
    FireMethod chargeStart;                 /* 0x80 */
    FireMethod chargeUpdate;                /* 0x88 */
    FireMethod chargeStop;                  /* 0x90 */
} FireVTable;

#define VCALL(self, method, pos, dir) ((self)->vtable->method.call((char *)(self) + (self)->vtable->method.delta, pos, dir))

/* Events of a frame. */
enum {
    FIRE_SHOT = 0x2,
    FIRE_CHARGE_START = 0x4,
    FIRE_CHARGE_UPDATE = 0x8,
    FIRE_CHARGE_STOP = 0x10
};

typedef struct PLAYER {
    char pad_000[0x2FC];
    char predictor[0x7B4];                  /* 0x2FC */
    const void *predictorConstraints;       /* 0xAB0 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern int rand(void);
extern void GetFirePos__22FireProjectileWithTurnP4VEC3b(FireProjectileWithTurn *self, VEC3 *out, int world);
extern float ENEMYTARGET_GetTargetDist__FUiPC4VEC3(unsigned int target, const VEC3 *pos);
extern void ENEMYTARGET_GetAimPos__FUiP4VEC3(unsigned int target, VEC3 *out);
extern void Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(const void *predictor, VEC2 *out, unsigned int frames, const void *constraints);
extern void TrackToTarget__22FireProjectileWithTurnPC4VEC3P4VEC3T2(FireProjectileWithTurn *self, const VEC3 *target, VEC3 *pos, VEC3 *dir);

static __inline__ int RandomBelow(int n)
{
    return n != 0 ? rand() % n : 0;
}

static __inline__ int RandomRange(int min, int max)
{
    return min + RandomBelow(max - min);
}

void PostAnimCallback__22FireProjectileWithTurnP4Moby(FireProjectileWithTurn *self, Moby *moby)
{
    FireProjectileWithTurnData *data = self->machine->data;
    VEC3 pos;
    VEC3 dir;
    VEC3 target;

    if (self->params->predict && self->config->projectileSpeed > 0.0f) {
        VEC3 firePos;
        VEC2 predicted;
        float distance;
        float frames;
        unsigned int lead;
        PLAYER *player;

        GetFirePos__22FireProjectileWithTurnP4VEC3b(self, &firePos, 1);
        distance = ENEMYTARGET_GetTargetDist__FUiPC4VEC3(0, &firePos);
        frames = (float)RandomRange((int)self->config->minLead, (int)self->config->maxLead);
        frames += distance / self->config->projectileSpeed;
        ENEMYTARGET_GetAimPos__FUiP4VEC3(0, &target);
        lead = (unsigned int)frames;
        player = g_pActivePlayer;
        Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(player->predictor, &predicted, lead, player->predictorConstraints);
        target.x = predicted.x;
        target.z = predicted.y;
    } else {
        ENEMYTARGET_GetAimPos__FUiP4VEC3(0, &target);
    }
    TrackToTarget__22FireProjectileWithTurnPC4VEC3P4VEC3T2(self, &target, &pos, &dir);
    if (data->flags & FIRE_CHARGE_START) {
        VCALL(self, chargeStart, &pos, &dir);
        data->flags &= ~FIRE_CHARGE_START;
    }
    if (data->flags & FIRE_CHARGE_UPDATE) {
        VCALL(self, chargeUpdate, &pos, &dir);
        data->flags &= ~FIRE_CHARGE_UPDATE;
    }
    if (data->flags & FIRE_CHARGE_STOP) {
        VCALL(self, chargeStop, &pos, &dir);
        data->flags &= ~FIRE_CHARGE_STOP;
    }
    if (data->flags & FIRE_SHOT) {
        VCALL(self, fire, &pos, &dir);
        data->flags &= ~FIRE_SHOT;
    }
}
