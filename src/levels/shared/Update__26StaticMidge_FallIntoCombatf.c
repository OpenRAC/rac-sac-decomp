/* Update__26StaticMidge_FallIntoCombatf -- 552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the fall: starts the falling animation, drops the midge faster and faster
 * until it meets the ground, then waits for the landing animation to end.
 */

/* One attack slot of the enemy controller. */
typedef struct AttackSlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} AttackSlot;

typedef struct ControllerData {
    AttackSlot slots[12];           /* 0x00 */
} ControllerData;

typedef struct ControllerMoby {
    char pad_00[0x58];
    ControllerData *data;           /* 0x58 */
} ControllerMoby;

typedef struct Navigate {
    char pad_00[0x38];
    ControllerMoby *controller;     /* 0x38 */
} Navigate;

typedef struct StaticMidgeVars {
    char pad_00[0x53];
    unsigned char slot;             /* 0x53 */
} StaticMidgeVars;

typedef struct { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    Navigate *params;               /* 0x54 */
    StaticMidgeVars *state;         /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
} Moby;

typedef struct FallData {
    float speed;                    /* 0x00 */
    unsigned char phase;            /* 0x04 */
    unsigned char done;             /* 0x05 */
} FallData;

typedef struct StateContext {
    char pad_00[0xC];
    FallData *data;                 /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct StaticMidge_FallIntoCombat {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
} StaticMidge_FallIntoCombat;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[4];
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

extern const VEC3 G_UpVector;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);
extern int MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(float *distance, CollSurfaceInfo *surface, const VEC3 *origin, float length, int category, int mask, Moby *filter);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void StaticMidge_Moved__FP4Moby(Moby *moby);

/* The slot of an enemy in the data of its controller. */
static __inline__ AttackSlot *GetSlot(ControllerMoby *controller, unsigned int slot)
{
    return &controller->data->slots[slot];
}

static __inline__ void AddScaled(VEC3 *v, const VEC3 *dir, float scale)
{
    v->x += dir->x * scale;
    v->y += dir->y * scale;
    v->z += dir->z * scale;
}

void Update__26StaticMidge_FallIntoCombatf(StaticMidge_FallIntoCombat *self, float dt)
{
    FallData *data = self->context->data;
    Moby *moby = self->context->moby;
    Navigate *navigate = moby->params;
    StaticMidgeVars *vars = moby->state;

    switch (data->phase) {
    case 1:
        moby->flags &= ~0x20;
        GetSlot(navigate->controller, vars->slot)->flags &= ~4;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 11, 0.125f, 0, 1, 0.0f);
        data->phase = 2;
        break;
    case 2: {
        CollSurfaceInfo surface;
        float distance;

        data->speed += 0.03f;
        if (data->speed > 0.3f) {
            data->speed = 0.3f;
        }
        if (MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(&distance, &surface, &moby->pos, data->speed, 0x838, 0, moby)) {
            AddScaled(&moby->pos, &G_UpVector, -distance);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 12, 0.125f, 0, 1, 0.0f);
            data->phase = 3;
            moby->flags &= ~0x400;
        } else {
            AddScaled(&moby->pos, &G_UpVector, -data->speed);
        }
        StaticMidge_Moved__FP4Moby(moby);
        break;
    }
    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            moby->mode = 0;
            data->done = 1;
        }
        break;
    }
}
