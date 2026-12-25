/* Begin__14WindFireAttack -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the attack's timers and flame slots, starts the suction vortex at the
 * boss's position and sets up the first prediction.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;
typedef struct TornadoConfig TornadoConfig;
typedef struct VortexData VortexData;

typedef struct BossParams {
    char pad_00[0x38];
    Moby *controller;               /* 0x38 */
} BossParams;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    BossParams *params;             /* 0x54 */
};

typedef struct FlameSlot {
    Moby *wall;                     /* 0x00 */
    float time;                     /* 0x04 */
} FlameSlot;

typedef struct WindFireData {
    int frame;                      /* 0x000 */
    int time;                       /* 0x004 */
    const VEC3 *center;             /* 0x008 */
    unsigned char firing;           /* 0x00C */
    FlameSlot slots[10];            /* 0x010 */
    int field_60;                   /* 0x060 */
    int nextSlot;                   /* 0x064 */
    VEC2 turn;                      /* 0x068 */
    char vortex[0x2F4];             /* 0x070 */
    int field_364;                  /* 0x364 */
} WindFireData;

typedef struct StateContext {
    char pad_00[0xC];
    WindFireData *data;             /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct WindFireAttack {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
} WindFireAttack;

extern const TornadoConfig D_L30_00298D20;

extern const VEC3 *FinalBossFightController_GetArenaCenterLocation__FP4Moby(Moby *controller);
extern void SuckCannonVortex_Init__FP4MobyP10VortexDataPC4VEC3PC13TornadoConfigb(Moby *moby, VortexData *vortex, const VEC3 *pos, const TornadoConfig *config, int flag);
extern void SetupNewPrediction__14WindFireAttack(WindFireAttack *self);

void Begin__14WindFireAttack(WindFireAttack *self)
{
    Moby *moby = self->context->moby;
    WindFireData *data = self->context->data;
    BossParams *params = moby->params;
    int i;

    data->field_364 = 0;
    data->nextSlot = 0;
    data->frame = 0;
    data->time = 0;
    data->center = FinalBossFightController_GetArenaCenterLocation__FP4Moby(params->controller);
    data->firing = 0;
    data->field_60 = 0;
    for (i = 0; i < 10; i++) {
        data->slots[i].wall = 0;
        data->slots[i].time = 0.0f;
    }
    SuckCannonVortex_Init__FP4MobyP10VortexDataPC4VEC3PC13TornadoConfigb(moby, (VortexData *)data->vortex, &moby->pos, &D_L30_00298D20, 0);
    SetupNewPrediction__14WindFireAttack(self);
}
