/* PostAnimCallback__23SpiderBot_FireLaserShotP4Moby -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the muzzle position, keeps it as the start of the laser and runs the
 * charge and fire events the animation raised.
 *
 * Adapted from rac-sac-decomp src/levels/shared/PostAnimCallback__19ArenaFireProjectileP4Moby.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct LaserData {
    char pad_000[8];
    unsigned int flags;             /* 0x008 */
    char pad_00C[0x14];
    Line_Group beam[3];             /* 0x020 */
    float angle;                    /* 0x140 */
    float turnSpeed;                /* 0x144 */
    unsigned char firing;           /* 0x148 */
    MATRIX4 gunMatrix;              /* 0x14C */
    VEC4 start;                     /* 0x18C */
    VEC4 end;                       /* 0x19C */
    float emitEnd;                  /* 0x1AC */
    float emitStart;                /* 0x1B0 */
} LaserData;

typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    LaserData *data;                /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ArenaFireConfig {
    char pad_00[0x15];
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

typedef struct LaserShotVtbl {
    char pad_00[0x60];
    AimMethod getFirePosition;      /* 0x60 */
    EventMethod fire;               /* 0x68 */
    EventMethod chargeStart;        /* 0x70 */
    EventMethod chargeUpdate;       /* 0x78 */
    EventMethod chargeStop;         /* 0x80 */
} LaserShotVtbl;

typedef struct SpiderBot_FireLaserShot {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const LaserShotVtbl *vtbl;      /* 0x08 */
    char pad_0C[8];
    const ArenaFireConfig *config;  /* 0x14 */
} SpiderBot_FireLaserShot;

extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);

#define CALL(object, method) (object)->vtbl->method.call((char *)(object) + (object)->vtbl->method.delta

static __inline__ void Copy(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void PostAnimCallback__23SpiderBot_FireLaserShotP4Moby(SpiderBot_FireLaserShot *self, Moby *moby)
{
    LaserData *data = self->machine->data;
    VEC3 position;

    if (data->firing) {
        const AimMethod *aim = &self->vtbl->getFirePosition;

        aim->call((char *)self + aim->delta, ENEMYTARGET_GetTargetPos__FUi(0), &position, 0, 0);
    } else {
        const AimMethod *aim = &self->vtbl->getFirePosition;

        aim->call((char *)self + aim->delta, ENEMYTARGET_GetTargetPos__FUi(0), &position, self->config->joint, 1);
    }
    Copy(&data->start, &position);
    if (data->flags & 4) {
        CALL(self, chargeStart), &position);
        data->flags &= ~4;
    }
    if (data->flags & 8) {
        CALL(self, chargeUpdate), &position);
        data->flags &= ~8;
    }
    if (data->flags & 0x10) {
        CALL(self, chargeStop), &position);
        data->flags &= ~0x10;
    }
    if (data->flags & 2) {
        CALL(self, fire), &position);
        data->flags &= ~2;
    }
}
