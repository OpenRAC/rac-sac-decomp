/* GetDesiredState__22FireProjectileWithTurn -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the attack until it is done, then asks the state machine for its default choice.
 * When that is the same attack again, it is ended and begun anew.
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

#define VCALL(self, method) ((self)->vtable->method.call((char *)(self) + (self)->vtable->method.delta))

extern FireProjectileWithTurn *GetDesiredStateDefault__12StateMachine(StateMachine *machine);

FireProjectileWithTurn *GetDesiredState__22FireProjectileWithTurn(FireProjectileWithTurn *self)
{
    if (self->machine->data->done) {
        FireProjectileWithTurn *next = GetDesiredStateDefault__12StateMachine(self->machine);

        if (next == self) {
            VCALL(self, end);
            VCALL(self, begin);
        }
        return next;
    }
    return self;
}
