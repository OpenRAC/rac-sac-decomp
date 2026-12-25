/* GetDesiredState__13NinjaHideIdle -- 1184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the ninja hidden until the player enters the alert area; then he appears at a
 * random place in front of the camera, turned towards the player, and once he has
 * arrived raises the alert to its third level. As in the retail code, the w component of
 * the side row is set to zero twice, and the zero x and z of the new place are
 * overwritten before they are read. The camera pointer is null, and is used without a
 * test, when the camera has not been updated yet. The results of
 * TRIGGER_ClampPointInside and Navigate_MakeValidPos are dropped.
 */

struct Moby;
struct Alert_Config;

typedef struct Alert_Data {
    char pad_00[0x10];
    int threatLevel;                        /* 0x10 */
} Alert_Data;

typedef struct AlertBehaviorData {
    Alert_Data *alert;                      /* 0x00 */
    const struct Alert_Config *config;      /* 0x04 */
    struct Moby *moby;                      /* 0x08 */
    void *idle;                             /* 0x0C */
    void *suspicious;                       /* 0x10 */
    void *searching;                        /* 0x14 */
} AlertBehaviorData;

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                            /* 0x00 */
} MATRIX4;

typedef struct NinjaParams {
    char pad_00[0x34];
    struct Moby *alertMoby;                 /* 0x34 */
    char pad_38[0x14];
    const struct Trigger *trigger;          /* 0x4C */
} NinjaParams;

typedef struct NinjaState {
    char pad_00[0x34];
    Alert_Data alert;                       /* 0x34 */
    AlertBehaviorData behavior;             /* 0x48 */
} NinjaState;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x14];
    NinjaParams *params;                    /* 0x54 */
    NinjaState *state;                      /* 0x58 */
    char pad_5C[0x8];
    int flags;                              /* 0x64 */
} Moby;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
    void *previous;                         /* 0x08 */
    void *data;                             /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;


typedef struct NinjaHideIdle {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NinjaHideIdle;

typedef struct PLAYER {
    MATRIX4 matrix;                         /* 0x00 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const VEC4 G_UpVector;
extern int rand(void);
extern float sqrtf(float x);
extern int Alert_CheckDetectArea__FP4Moby(Moby *moby);
extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(Moby *alertMoby, Moby *moby, Alert_Data *alert, int level, const VEC4 *pos);
extern void *STEALTHSHARED_GetDesiredStateDefault__FP5StateP17AlertBehaviorData(void *state, AlertBehaviorData *behavior);
extern const VEC4 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(const struct Trigger *trigger, VEC4 *point);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const void *navigate, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern void GU_DamageBreakables__FfPC4VEC3Ui(float radius, const VEC4 *pos, unsigned int flags);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int force, float start);
extern void RobotNinja_Moved__FP4Moby(Moby *moby);

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return rand() * (1.0f / 2147483648.0f) * range + min;
}

static __inline__ float NormalizeXZ(VEC4 *v)
{
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 9.5367431640625e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = 1.0f / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

static __inline__ void SetPlace(VEC4 *pos, const VEC4 *place)
{
    pos->x = place->x;
    pos->z = place->z;
}

static __inline__ void GetDirectionXZ(VEC4 *out, const VEC4 *to, const VEC4 *from)
{
    out->x = to->x - from->x;
    out->z = to->z - from->z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void SetAffine(MATRIX4 *m)
{
    m->row[0].w = 0.0f;
    m->row[1].w = 0.0f;
    m->row[2].w = 0.0f;
    m->row[3].w = 1.0f;
}

static __inline__ void BuildBasis(MATRIX4 *m, const VEC4 *forward, const VEC4 *up)
{
    Cross(&m->row[0], up, forward);
    m->row[0].w = 0.0f;
    Normalize(&m->row[0]);
    Cross(&m->row[1], &m->row[2], &m->row[0]);
    SetAffine(m);
}

/* Turns a matrix towards a point at its own height. */
static __inline__ void TurnTo(MATRIX4 *m, const VEC4 *target)
{
    GetDirectionXZ(&m->row[2], target, &m->row[3]);
    NormalizeXZ(&m->row[2]);
    BuildBasis(m, &m->row[2], &G_UpVector);
}

void *GetDesiredState__13NinjaHideIdle(NinjaHideIdle *self)
{
    Moby *moby = self->machine->moby;
    NinjaParams *params = moby->params;
    NinjaState *state = moby->state;

    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 8) {
        if (Alert_CheckDetectArea__FP4Moby(params->alertMoby)) {
            const MATRIX4 *camera = g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
            VEC4 place = (VEC4) { 0.0f, moby->matrix.row[3].y };
            const VEC4 *target;
            float distance = RandomRange(3.0f, 8.0f);
            float side;

            target = ENEMYTARGET_GetTargetPos__FUi(0);
            place.x = target->x + camera->row[2].x * distance;
            place.z = target->z + camera->row[2].z * distance;
            side = RandomRange(-3.0f, 3.0f);
            place.x += camera->row[0].x * side;
            place.z += camera->row[0].z * side;
            if (params->trigger != 0) {
                TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(params->trigger, &place);
            }
            Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(params, &place, 0, 0);
            SetPlace(&moby->matrix.row[3], &place);
            TurnTo(&moby->matrix, ENEMYTARGET_GetTargetPos__FUi(0));
            RobotNinja_Moved__FP4Moby(moby);
            GU_DamageBreakables__FfPC4VEC3Ui(5.0f, &moby->matrix.row[3], 0);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, 0, 0.125f, 0, 1, 0.0f);
            self->machine->moby->flags &= ~0x20;
        }
    } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->machine->moby, 1)) {
        Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(params->alertMoby, moby, &state->alert, 3, &g_pActivePlayer->matrix.row[3]);
        return STEALTHSHARED_GetDesiredStateDefault__FP5StateP17AlertBehaviorData(self, &state->behavior);
    }
    return self;
}
