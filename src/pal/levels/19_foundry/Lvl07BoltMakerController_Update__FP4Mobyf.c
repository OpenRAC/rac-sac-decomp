/* Lvl07BoltMakerController_Update__FP4Mobyf -- 2700 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the fight around the bolt maker: the machine works until the player comes close, then its conveyors lose
 * their loads and the guards notice the player. Once every guard is gone the doors rise, and they come down
 * again when the player has passed. The fourth components of the measured scale and of the matrix rows copied to
 * the models of the doors are never set.
 */

/* Absolute value as the engine's math library takes it: retail never moves code across it. */
static __inline__ float EeAbs(float x)
{
    float r;

    __asm__ __volatile__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* n divided by the square root of x, in one instruction. */
static __inline__ float EeRsqrt(float n, float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\trsqrt.s %0,%1,%2" : "=f"(r) : "f"(n), "f"(x));
    return r;
}

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;

typedef union AVec3 {
    u128 q;
    struct {
        float x;                    /* 0x00 */
        float y;                    /* 0x04 */
        float z;                    /* 0x08 */
    } v;
} AVec3;

typedef struct AMtx {
    AVec3 row[4];
} AMtx;

/* Four rows of three floats, each padded to 16 bytes. */
typedef struct MATRIX43 {
    float m[4][4];
} MATRIX43;

typedef struct ApeDef {
    char pad_00[0x60];
    unsigned int typeId;            /* 0x60 */
} ApeDef;

typedef struct ApeObj {
    char pad_00[0x10];
    AMtx mtx;                       /* 0x10 */
    char pad_50[0x40];
    AVec3 scale;                    /* 0x90 */
    unsigned long long flags;       /* 0xA0 */
    char pad_A8[0x24];
    ApeDef *def;                    /* 0xCC */
} ApeObj;

/* A flag kept in one byte. */
typedef struct Bool8 {
    unsigned char value;            /* 0x00 */
} Bool8;

extern const AVec3 _10AVec3Const$ONE;
extern void Dirty__6ApeObj(ApeObj *object);
extern AVec3 *__aml__5AVec3f(AVec3 *self, float s);

static __inline__ Bool8 IsNear(float a, float b, float tolerance)
{
    Bool8 near;

    near.value = EeAbs(a - b) < tolerance;
    return near;
}

static __inline__ Bool8 AVec3_IsNear(const AVec3 *a, const AVec3 *b, float tolerance)
{
    Bool8 near;

    near.value = IsNear(a->v.x, b->v.x, tolerance).value && IsNear(a->v.y, b->v.y, tolerance).value
        && IsNear(a->v.z, b->v.z, tolerance).value;
    return near;
}

static __inline__ void SetFlag(unsigned long long *flags, int bit, unsigned long long on)
{
    unsigned long long old = *flags;

    *flags = (old & ~(1ULL << bit)) | on << bit;
}

static __inline__ void Object_SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    SetFlag(&object->flags, 34, !AVec3_IsNear(&object->scale, &_10AVec3Const$ONE, 0.00001f).value);
    Dirty__6ApeObj(object);
}

static __inline__ void CopyMatrix(AMtx *dst, const AMtx *src)
{
    u128 r0 = src->row[0].q;
    u128 r1 = src->row[1].q;
    u128 r2 = src->row[2].q;
    u128 r3 = src->row[3].q;

    dst->row[0].q = r0;
    dst->row[1].q = r1;
    dst->row[2].q = r2;
    dst->row[3].q = r3;
}

static __inline__ void Object_SetMatrix(ApeObj *object, const AMtx *mtx)
{
    CopyMatrix(&object->mtx, mtx);
    Dirty__6ApeObj(object);
}

static __inline__ void AVec3_Set(AVec3 *v, float x, float y, float z)
{
    v->v.x = x;
    v->v.y = y;
    v->v.z = z;
}

static __inline__ void AVec3_FromRow(AVec3 *v, const float *row)
{
    AVec3_Set(v, row[0], row[1], row[2]);
}

static __inline__ AVec3 *Row(AMtx *m, int i)
{
    return &m->row[i];
}

/* A plain matrix as an aligned one. */
static __inline__ void AMtx_FromMatrix43(AMtx *m, const MATRIX43 *src)
{
    AVec3_FromRow(Row(m, 0), src->m[0]);
    AVec3_FromRow(Row(m, 1), src->m[1]);
    AVec3_FromRow(Row(m, 2), src->m[2]);
    AVec3_FromRow(Row(m, 3), src->m[3]);
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->v.x, a->v.y, a->v.z, b->v.x, b->v.y, b->v.z);
}

static __inline__ void Normalize(AVec3 *v)
{
    __aml__5AVec3f(v, EeRsqrt(1.0f, Dot(v, v)));
}

/* Gives the model the matrix, its scale kept apart from its axes. */
static __inline__ void Object_SetScaledMatrix(ApeObj *object, const MATRIX43 *src)
{
    AVec3 scale;
    AMtx m;
    AMtx tmp;
    int scaled = 0;

    AMtx_FromMatrix43(&tmp, src);
    CopyMatrix(&m, &tmp);
    scale.v.x = Dot(Row(&m, 0), Row(&m, 0));
    scale.v.y = Dot(Row(&m, 1), Row(&m, 1));
    scale.v.z = Dot(Row(&m, 2), Row(&m, 2));
    if (EeAbs(scale.v.x - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.x = EeSqrt(scale.v.x);
        Normalize(Row(&m, 0));
    }
    if (EeAbs(scale.v.y - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.y = EeSqrt(scale.v.y);
        Normalize(Row(&m, 1));
    }
    if (EeAbs(scale.v.z - 1.0f) > 0.0001f) {
        scaled = 1;
        scale.v.z = EeSqrt(scale.v.z);
        Normalize(Row(&m, 2));
    }
    if (scaled)
        Object_SetScale(object, &scale);
    else if (object->def->typeId == 0x6B11F90E)
        Object_SetScale(object, &_10AVec3Const$ONE);
    Object_SetMatrix(object, &m);
}

typedef struct Moby Moby;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int nextForm;          /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

struct Moby {
    MATRIX43 mtx;                   /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    void *anim;                     /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int id;                /* 0x5C */
    char pad_60[4];
    int flags;                      /* 0x64 */
    float alpha;                    /* 0x68 */
    unsigned int color;             /* 0x6C */
    float timer;                    /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    char pad_76[3];
    unsigned char glow;             /* 0x79 */
    char pad_7A;
    unsigned char section;          /* 0x7B */
    ApeObj *ownObject;              /* 0x7C */
};

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float range, unsigned char a, int b);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

/* Gives the model of a moby the matrix of the moby. */
static __inline__ void Moby_UpdateObject(Moby *moby)
{
    ApeObj *object = moby->object;

    if (object != 0)
        Object_SetScaledMatrix(object, &moby->mtx);
}

typedef struct Trigger Trigger;
typedef struct BlendToCameraContext BlendToCameraContext;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct GuardSlot {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x1C];
} GuardSlot;

typedef struct MobyHandlers {
    char pad_00[0x28];
    void (*moved)(Moby *moby);      /* 0x28 */
} MobyHandlers;

typedef struct DoorType {
    char pad_00[0x10];
    MobyHandlers *handlers;         /* 0x10 */
} DoorType;

typedef struct Row4 {
    float x, y, z, w;
} Row4;

typedef struct Placed {
    Row4 right;                     /* 0x00 */
    Row4 up;                        /* 0x10 */
    Row4 forward;                   /* 0x20 */
    Row4 pos;                       /* 0x30 */
} Placed;

typedef struct ControllerParams {
    char pad_00[8];
    Moby *conveyors[2];             /* 0x08 */
    char pad_10[8];
    Moby *fallWave;                 /* 0x18 */
    Moby *firstGuards;              /* 0x1C */
    Moby *secondGuards;             /* 0x20 */
    Moby *doors[2];                 /* 0x24 */
    void *camera;                   /* 0x2C */
    Moby *thieves[4];               /* 0x30 */
    Moby *midges[2];                /* 0x40 */
    const Trigger *startTrigger;    /* 0x48 */
    char pad_4C[4];
    const Trigger *areaTrigger;     /* 0x50 */
    const Trigger *passedTrigger;   /* 0x54 */
    const Trigger *doorTrigger;     /* 0x58 */
} ControllerParams;

typedef struct ControllerState {
    char pad_00[0x10];
    float doorHeight;               /* 0x10 */
    unsigned int sound;             /* 0x14 */
} ControllerState;

typedef struct Player {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x58];
    unsigned int buttons;           /* 0x94 */
} Player;

typedef struct PlayerRef {
    Player *player;
} PlayerRef;

extern PlayerRef g_pActivePlayer;

typedef void (*CameraUpdate)(void);
extern unsigned char g_cam_HasBeenUpdated;
extern const MATRIX4 g_cam_worldMat;
extern BlendToCameraContext D_L19_003BEF10;
extern const SOUND_ASSET_HANDLE D_L19_003BEF88;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern int TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(const Trigger *trigger, float *x, float *z);
extern void Lvl07BoltMakerController_UpdateDoors__FP4Moby(Moby *self);
extern void BoltThief_NoAlert__FP4Mobyb(Moby *thief, int on);
extern void BoltThief_NoMoreHoover__FP4Moby(Moby *thief);
extern void BoltThief_SetSuspicionPoint__FP4MobyPC4VEC3(Moby *thief, const VEC3 *point);
extern void StaticMidge_NoAlert__FP4Mobyb(Moby *midge, int on);
extern void StaticMidge_SetSuspicionPoint__FP4MobyPC4VEC3(Moby *midge, const VEC3 *point);
extern void Lvl07FallWave_TheyAllFallDown__FP4Moby(Moby *wave);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(int id, CameraUpdate callback, void *data, const MATRIX4 *from, float speed, BlendToCameraContext *context);
extern int FIRSTPERSON_IsActive__FP6PLAYER(Player *player);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(Player *player, int now);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void CAMSHAKE_VelocityImpulse__FPC4VEC3(const VEC3 *impulse);
extern void GLOBALVARS_SetDoorOpen__FUi(unsigned int door);

static __inline__ const MATRIX4 *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated)
        return &g_cam_worldMat;
    return 0;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

/* Shakes the picture along the view of the player. */
static __inline__ void Shake(void)
{
    VEC3 impulse;

    Scale(&impulse, &g_pActivePlayer.player->forward, 20.0f);
    CAMSHAKE_VelocityImpulse__FPC4VEC3(&impulse);
}

static __inline__ unsigned int CountGuards(const Moby *group)
{
    const GuardSlot *slots = group->state;
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (slots[i].moby != 0)
            count++;
    }
    return count;
}

static __inline__ unsigned int PlayDoorSound(Moby *self)
{
    return MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L19_003BEF88, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}

static __inline__ float *Height(Moby *moby)
{
    return &((Placed *)moby)->pos.y;
}

/* Calls the moved handler of each door. */
static __inline__ void DoorsMoved(ControllerParams *params)
{
    unsigned int i;

    for (i = 0; i < 2; i++)
        ((DoorType *)params->doors[i]->type)->handlers->moved(params->doors[i]);
}

void Lvl07BoltMakerController_Update__FP4Mobyf(Moby *self, float dt)
{
    ControllerParams *params = self->params;
    ControllerState *state = self->state;
    Player *player = g_pActivePlayer.player;
    const VEC3 *point = &player->pos;

    if (!TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->areaTrigger, point))
        return;
    switch (self->mode) {
    case 0:
        Lvl07BoltMakerController_UpdateDoors__FP4Moby(self);
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->startTrigger, point)) {
            {
                unsigned int i;

                for (i = 0; i < 4; i++)
                    BoltThief_NoAlert__FP4Mobyb(params->thieves[i], 1);
            }
            {
                unsigned int i;

                for (i = 0; i < 2; i++)
                    StaticMidge_NoAlert__FP4Mobyb(params->midges[i], 1);
            }
            self->timer = 2.0f;
            self->mode = 1;
            {
                unsigned int i;

                for (i = 0; i < 2; i++)
                    params->conveyors[i]->flags |= 0x200000;
            }
        }
        break;
    case 1:
        if (player->buttons & 0x60)
            self->timer = 0.0f;
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            {
                unsigned int i;

                for (i = 0; i < 4; i++) {
                    BoltThief_NoAlert__FP4Mobyb(params->thieves[i], 0);
                    BoltThief_NoMoreHoover__FP4Moby(params->thieves[i]);
                    BoltThief_SetSuspicionPoint__FP4MobyPC4VEC3(params->thieves[i], point);
                }
            }
            {
                unsigned int i;

                for (i = 0; i < 2; i++) {
                    StaticMidge_NoAlert__FP4Mobyb(params->midges[i], 0);
                    StaticMidge_SetSuspicionPoint__FP4MobyPC4VEC3(params->midges[i], point);
                }
            }
            self->timer = 0.0f;
            self->mode = 2;
        }
        break;
    case 2:
        if (CountGuards(params->firstGuards) == 0) {
            Lvl07FallWave_TheyAllFallDown__FP4Moby(params->fallWave);
            self->mode = 3;
        }
        break;
    case 3:
        if (CountGuards(params->secondGuards) == 0) {
            const MATRIX4 *view = CameraMatrix();

            CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(0,
                CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, params->camera, view, -1.0f / (0.5f * 25.0f), &D_L19_003BEF10);
            if (FIRSTPERSON_IsActive__FP6PLAYER(g_pActivePlayer.player))
                FIRSTPERSON_ExitState__FP6PLAYERb(g_pActivePlayer.player, 0);
            CONTROLLER_SetActiveContext__FUi(0x200);
            self->mode = 4;
            state->sound = PlayDoorSound(self);
        }
        break;
    case 4:
        {
            unsigned int i;

            for (i = 0; i < 2; i++)
                *Height(params->doors[i]) += 0.05f;
        }
        if (*Height(params->doors[0]) > state->doorHeight + 3.0f) {
            {
                unsigned int i;

                for (i = 0; i < 2; i++)
                    *Height(params->doors[i]) = state->doorHeight + 3.0f;
            }
            CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(0,
                CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, params->camera, -1.0f / (0.5f * 25.0f), &D_L19_003BEF10);
            CONTROLLER_SetActiveContext__FUi(2);
            self->timer = 0.0f;
            MOBY_StopSound__FUi(state->sound);
            Shake();
            self->mode = 5;
        }
        DoorsMoved(params);
        break;
    case 5:
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->passedTrigger, point)) {
            self->mode = 6;
            state->sound = PlayDoorSound(self);
        }
        break;
    case 6:
        {
            unsigned int i;

            for (i = 0; i < 2; i++)
                *Height(params->doors[i]) -= 0.1f;
        }
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->doorTrigger, point))
            TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(params->doorTrigger, &player->pos.x, &player->pos.z);
        if (*Height(params->doors[0]) < state->doorHeight) {
            {
                unsigned int i;

                for (i = 0; i < 2; i++)
                    *Height(params->doors[i]) = state->doorHeight;
            }
            self->timer = 0.0f;
            Shake();
            MOBY_StopSound__FUi(state->sound);
            GLOBALVARS_SetDoorOpen__FUi(self->id);
            self->mode = 7;
        }
        DoorsMoved(params);
        break;
    case 7:
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        break;
    }
    {
        Moby **door = params->doors;
        unsigned int i;

        for (i = 0; i < 2; i++, door++)
            Moby_UpdateObject(*door);
    }
}
