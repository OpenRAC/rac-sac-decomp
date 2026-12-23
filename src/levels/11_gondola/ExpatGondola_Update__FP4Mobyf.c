/* ExpatGondola_Update__FP4Mobyf -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of the gondola expat: switches its form with the cheat, runs
 * its timers, joins the enemy controller once it is inside its trigger, is
 * destroyed when it leaves it again, and runs the state machine.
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

typedef struct MobyForm {
    char pad_00[4];
    void *geometry;                 /* 0x04 */
    char pad_08[0x2C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct ApeObj ApeObj;

typedef struct ApeObjVtbl {
    char pad_00[0x48];
    short setGeometryDelta;         /* 0x48 */
    short setGeometryIndex;         /* 0x4A */
    void (*setGeometry)(void *self, void *geometry);    /* 0x4C */
} ApeObjVtbl;

struct ApeObj {
    char pad_00[0xC];
    const ApeObjVtbl *vtbl;         /* 0x0C */
};

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[3];
    MobyAnim *anim;                 /* 0x48 */
    ApeObj *object;                 /* 0x4C */
    char pad_50[8];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x30];
} StateMachine;

typedef struct Navigate {
    char pad_00[0x10];
} Navigate;

typedef struct GondolaState {
    char pad_00[0x24];
    Moby *controller;               /* 0x24 */
    StateMachine machine;           /* 0x28 */
    Navigate navigate;              /* 0x58 */
    const void *trigger;            /* 0x68 */
    char pad_6C[0x20];
    int enemySlot;                  /* 0x8C */
    float timer_90;                 /* 0x90 */
    float timer_94;                 /* 0x94 */
    float timer_98;                 /* 0x98 */
} GondolaState;

typedef struct ControllerState {
    char pad_00[0x188];
    int pendingCount;               /* 0x188 */
} ControllerState;

extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern int GU_IsOnScreen__FPC4VEC3(const VEC4 *position);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC4 *point);
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy,
                                                      Navigate *navigate, float radius, float height);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Update__12StateMachinef(StateMachine *self, float dt);
extern void ExpatGondola_Moved__FP4Moby(Moby *self);

static __inline__ void CountDown(float *timer, float dt)
{
    *timer -= dt;
    if (*timer <= 0.0f)
        *timer = 0.0f;
}

void ExpatGondola_Update__FP4Mobyf(Moby *self, float dt)
{
    GondolaState *state = self->state;
    unsigned char form;

    self->anim->speed = 1.0f;
    form = self->form;
    self->form = CHEAT_IsActive__FUi(9) != 0;
    if (form != self->form && self->object != 0) {
        ApeObj *object = self->object;

        object->vtbl->setGeometry((char *)object + object->vtbl->setGeometryDelta,
                                  self->type->forms[self->form].geometry);
    }

    if (!GU_IsOnScreen__FPC4VEC3(&self->matrix.row[3]))
        state->timer_90 -= dt;
    CountDown(&state->timer_90, dt);
    CountDown(&state->timer_94, dt);
    CountDown(&state->timer_98, dt);

    if (!(self->flags & 8) && state->enemySlot == 0xFF
        && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(state->trigger, &self->matrix.row[3])) {
        state->enemySlot = EnemyController_Add__FP4MobyT0P8Navigateff(
            state->controller, self, &state->navigate, 0.35f, 0.35f);
        ((ControllerState *)state->controller->state)->pendingCount--;
    } else if (state->enemySlot != 0xFF
               && !TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(state->trigger, &self->matrix.row[3])) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }

    Update__12StateMachinef(&state->machine, dt);
    if (self->flags & 1)
        ExpatGondola_Moved__FP4Moby(self);
}
