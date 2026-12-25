/* Update__20SensorDogState_Introf -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the sensor dog along the floor with its entrance animation, and lets it idle
 * at normal animation speed when the animation is over. The results of the floor movement
 * and of the ground check are not used.
 */

typedef struct {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
    float w; /* 0x0C */
} VEC4;

typedef struct {
    char pad_00[0x68];
} AnimTranslator;

typedef struct Trigger Trigger;

typedef struct Navigate {
    char pad_00[0x10];
    Trigger *trigger; /* 0x10 */
} Navigate;

typedef struct {
    VEC4 vel;      /* 0x00 */
    VEC4 dir;      /* 0x10 */
    VEC4 accel;    /* 0x20 */
    float rate_a;  /* 0x30 */
    float rate_b;  /* 0x34 */
    float rate_c;  /* 0x38 */
} SensorDogSteer;

typedef struct {
    char pad_00[0x10];
    int slot;                   /* 0x10 */
    int anim;                   /* 0x14 */
    float travel;               /* 0x18 */
    AnimTranslator translator;  /* 0x1C */
    char machine[0x5C];         /* 0x84 */
    SensorDogSteer leap_steer;  /* 0xE0 */
    SensorDogSteer wind_steer;  /* 0x11C */
    char pad_158[0x38];
    char idle_state[0xC];       /* 0x190 */
    char chase_state[0xC];      /* 0x19C */
} SensorDogVars;

typedef struct {
    char pad_00[0x10];
    float speed; /* 0x10 */
} MobyAnim;

typedef struct Moby {
    VEC4 right;          /* 0x00 */
    VEC4 up;             /* 0x10 */
    VEC4 fwd;            /* 0x20 */
    VEC4 pos;            /* 0x30 */
    char pad_40[6];
    unsigned char state; /* 0x46 */
    MobyAnim *anim;      /* 0x48 */
    char pad_4C[8];
    Navigate *nav;       /* 0x54 */
    SensorDogVars *vars; /* 0x58 */
} Moby;

typedef struct {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} SensorDogOwner;

typedef struct {
    char pad_00[4];
    SensorDogOwner *owner; /* 0x04 */
} SensorDogState_Intro;

extern const VEC3 *AnimTranslator_GetFrameTrans__FP14AnimTranslator(AnimTranslator *translator);
extern void AnimTranslator_Stop__FP14AnimTranslator(AnimTranslator *translator);
extern int GU_MoveAlongFloor__FP4VEC4PC4VEC3P7TriggerPff(VEC4 *pos, const VEC3 *move, Trigger *trigger, float *height, float radius);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *nav, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern void SensorDog_Moved__FP4Moby(Moby *moby);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void SetActiveState__12StateMachineP5State(void *machine, void *state);

void Update__20SensorDogState_Introf(SensorDogState_Intro *self, float dt)
{
    Moby *moby = self->owner->moby;
    Navigate *nav = moby->nav;
    SensorDogVars *vars = moby->vars;

    GU_MoveAlongFloor__FP4VEC4PC4VEC3P7TriggerPff(&moby->pos, AnimTranslator_GetFrameTrans__FP14AnimTranslator(&vars->translator),
                                                  0, 0, 0.2f);
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(nav, &moby->pos, 0, 5);
    SensorDog_Moved__FP4Moby(moby);
    GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.5f, 0.5f, 0);
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        moby->anim->speed = 1.0f;
        AnimTranslator_Stop__FP14AnimTranslator(&vars->translator);
        SetActiveState__12StateMachineP5State(vars->machine, vars->idle_state);
    }
}
