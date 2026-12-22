/* __12DroneContent -- 528 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of an enemy: its state machine and the object of
 * every state it can be in.
 */

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

/* One behaviour of an enemy; every kind of state has its own vtable. */
typedef struct State {
    int f0;                                 /* 0x00 */
    int f4;                                 /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct Quat {
    float x, y, z, w;
} Quat;

typedef struct DroneContent {
    char pad_00[0x4];
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x64];
    Quat rotation;                          /* 0x06C */
    char pad_7C[0x10];
    Quat rotation2;                         /* 0x08C */
    char pad_9C[0x18];
    Quat rotation3;                         /* 0x0B4 */
    char pad_C4[0x38];
    StateMachine machine;                   /* 0x0FC */
    State droneIdle;                        /* 0x110 */
    char pad_11C[0x8];
    State dronePatrol;                      /* 0x124 */
    char pad_130[0x18];
    State droneIntro;                       /* 0x148 */
    char pad_154[0x4];
    State droneArm;                         /* 0x158 */
    char pad_164[0x8];
    State droneDisarm;                      /* 0x16C */
    char pad_178[0x8];
    State droneFire;                        /* 0x180 */
    char pad_18C[0xC];
    State droneSuspicious;                  /* 0x198 */
    char pad_1A4[0x8];
    State droneGetHit;                      /* 0x1AC */
    char pad_1B8[0x8];
    State droneDeath;                       /* 0x1C0 */
    char pad_1CC[0xC];
    State droneHypnotized;                  /* 0x1D8 */
    char pad_1E4[0xC];
    State droneKnucklesKnockback;           /* 0x1F0 */
    char pad_1FC[0x30];
    State droneStrafeController;            /* 0x22C */
    char pad_238[0x34];
    State droneStrafeTowardsTarget;         /* 0x26C */
    char pad_278[0x4];
    State droneStrafeBetweenShots;          /* 0x27C */
    char pad_288[0x8];
    int f290;                               /* 0x290 */
} DroneContent;

extern const char _vt$5State[];
extern const char _vt$12DroneContent[];
extern const char _vt$10Drone_Idle[];
extern const char _vt$12Drone_Patrol[];
extern const char _vt$11Drone_Intro[];
extern const char _vt$9Drone_Arm[];
extern const char _vt$12Drone_Disarm[];
extern const char _vt$10Drone_Fire[];
extern const char _vt$16Drone_Suspicious[];
extern const char _vt$12Drone_GetHit[];
extern const char _vt$11Drone_Death[];
extern const char _vt$15DroneHypnotized[];
extern const char _vt$22DroneKnucklesKnockback[];
extern const char _vt$21DroneStrafeController[];
extern const char _vt$24DroneStrafeTowardsTarget[];
extern const char _vt$23DroneStrafeBetweenShots[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

static __inline__ void InitQuat(Quat *self)
{
    self->x = 0.0f;
    self->y = 0.0f;
    self->z = 0.0f;
    self->w = 1.0f;
}

DroneContent *__12DroneContent(DroneContent *self)
{
    self->vtbl = _vt$12DroneContent;
    InitQuat(&self->rotation);
    InitQuat(&self->rotation2);
    InitQuat(&self->rotation3);
    __12StateMachine(&self->machine);
    InitState(&self->droneIdle, _vt$10Drone_Idle);
    InitState(&self->dronePatrol, _vt$12Drone_Patrol);
    InitState(&self->droneIntro, _vt$11Drone_Intro);
    InitState(&self->droneArm, _vt$9Drone_Arm);
    InitState(&self->droneDisarm, _vt$12Drone_Disarm);
    InitState(&self->droneFire, _vt$10Drone_Fire);
    InitState(&self->droneSuspicious, _vt$16Drone_Suspicious);
    InitState(&self->droneGetHit, _vt$12Drone_GetHit);
    InitState(&self->droneDeath, _vt$11Drone_Death);
    InitState(&self->droneHypnotized, _vt$15DroneHypnotized);
    InitState(&self->droneKnucklesKnockback, _vt$22DroneKnucklesKnockback);
    InitState(&self->droneStrafeController, _vt$21DroneStrafeController);
    InitState(&self->droneStrafeTowardsTarget, _vt$24DroneStrafeTowardsTarget);
    InitState(&self->droneStrafeBetweenShots, _vt$23DroneStrafeBetweenShots);
    self->f290 = 0;
    return self;
}
