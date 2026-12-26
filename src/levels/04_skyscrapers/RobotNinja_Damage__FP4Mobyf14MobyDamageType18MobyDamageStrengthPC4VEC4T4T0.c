/* RobotNinja_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 648 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies damage to a robot ninja: fails a skill point for most sources, lets the
 * current state handle the hit, alerts the ninja and starts its death or the
 * knockback for the strength of the hit.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Navigate Navigate;
typedef struct Moby Moby;

typedef struct State {
    char pad_00[0x18];
} State;

typedef struct StateMachine {
    State *first;                           /* 0x00 */
    State *current;                         /* 0x04 */
} StateMachine;

typedef struct Alert {
    void *data;                             /* 0x00 */
    const void *config;                     /* 0x04 */
    Moby *controller;                       /* 0x08 */
} Alert;

typedef struct NinjaParams {
    char pad_00[0x34];
    Moby *alertController;                  /* 0x34 */
} NinjaParams;

typedef struct NinjaContent {
    float health;                           /* 0x000 */
    char pad_004[0x1C];
    StateMachine machine;                   /* 0x020 */
    char pad_028[0x20];
    Alert alert;                            /* 0x048 */
    char pad_054[0xC4];
    State getHit;                           /* 0x118 */
    char pad_130[4];
    State state_134;                        /* 0x134 */
    char pad_14C[0x24];
    State death;                            /* 0x170 */
    char pad_188[4];
    State state_18C;                        /* 0x18C */
    char pad_1A4[0x44];
    State state_1E8;                        /* 0x1E8 */
} NinjaContent;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                        /* 0x30 */
    char pad_34[0x17];
    unsigned char category;                 /* 0x4B */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[4];
    MobyType *type;                         /* 0x40 */
    char pad_44[0x10];
    NinjaParams *params;                    /* 0x54 */
    NinjaContent *content;                  /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
};

extern unsigned char g_skillPointTempData[];
extern float D_L04_002CE208[3];
extern float D_L04_002CE214;
extern float D_L04_002CE218[3];
extern float D_L04_002CE224;
extern int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    StateMachine *machine, float damage, int type, int strength,
    const VEC4 *direction, const VEC4 *impact, Moby *source);
extern int Alert_CheckDamageAlertChange__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4PC4VEC3Ui(
    Moby *controller, Moby *self, const void *config, void *data,
    const void *matrix, const void *direction, unsigned int level);
extern void Alert_SetAlerted__FP4MobyPC4VEC3(Moby *moby, const VEC3 *point);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(
    State *self, Navigate *navigate, float a, float b, float c,
    const VEC4 *direction, const VEC4 *impact, Moby *source, const void *anims);

static __inline__ StateMachine *GetStateMachine(NinjaContent *self)
{
    return &self->machine;
}

static __inline__ State *GetActiveState(StateMachine *self)
{
    return self->current;
}

/* -1 leaves the hit to the ninja itself. */
static __inline__ int IsHandled(int result)
{
    return result != -1;
}

static __inline__ void CheckDamage(Alert *self, Moby *moby, const VEC4 *direction, unsigned int level)
{
    Alert_CheckDamageAlertChange__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4PC4VEC3Ui(
        self->controller, moby, self->config, self->data, moby, direction, level);
}

static __inline__ void SetVector(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int RobotNinja_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength,
    const VEC4 *direction, const VEC4 *impact, Moby *source)
{
    NinjaContent *content = self->content;
    NinjaParams *params = self->params;
    State *active;
    VEC3 point;
    int result;

    if (content->machine.current == 0 || (self->flags & 8)) {
        return 0;
    }
    if (source != 0 && source->type->category != 9 && source->type->id != 0x422D8F0B) {
        if (g_skillPointTempData[0xE] > 0 && g_skillPointTempData[0xE] < 0x40) {
            g_skillPointTempData[0xE] = 0x80;
        }
    }

    result = HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        GetStateMachine(content), damage, type, strength, direction, impact, source);
    if (IsHandled(result)) {
        return result;
    }

    CheckDamage(&content->alert, self, direction, 2);
    if (direction != 0) {
        SetVector(&point, direction->x, direction->y, direction->z);
    } else if (source != 0) {
        CopyVector(&point, &source->pos);
    } else {
        CopyVector(&point, &self->pos);
    }
    Alert_SetAlerted__FP4MobyPC4VEC3(params->alertController, &point);

    content->health -= damage;
    active = GetActiveState(GetStateMachine(content));
    if (active == &content->getHit || active == &content->death
        || active == &content->state_1E8 || active == &content->state_18C) {
        return 2;
    }
    if (content->health <= 0.0f) {
        SetActiveState__12StateMachineP5State(GetStateMachine(content), &content->death);
        StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(
            &content->death, (Navigate *)params, 1.0f, D_L04_002CE214, D_L04_002CE224,
            direction, impact, source, 0);
        return 3;
    }
    if (active != &content->state_134) {
        SetActiveState__12StateMachineP5State(GetStateMachine(content), &content->getHit);
        StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(
            &content->getHit, (Navigate *)params, 1.0f, D_L04_002CE208[strength], D_L04_002CE218[strength],
            direction, impact, source, 0);
    }
    return 2;
}
