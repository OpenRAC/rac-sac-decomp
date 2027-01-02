/* Update__19SensorDogState_Idlef -- 364 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the sensor dog's idling: it goes over to the chase as soon as it can, and
 * otherwise alternates between standing still for a random time and playing an idle
 * animation. The state byte is read and tested for 0 a second time after CanActivate has
 * refused the chase, as in the retail code.
 */

typedef struct {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
    float w; /* 0x0C */
} VEC4;

typedef struct {
    char pad_00[0x68];
} AnimTranslator;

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

typedef struct Moby {
    VEC4 right;          /* 0x00 */
    VEC4 up;             /* 0x10 */
    VEC4 fwd;            /* 0x20 */
    VEC4 pos;            /* 0x30 */
    char pad_40[6];
    unsigned char state; /* 0x46 */
    char pad_47[0xD];
    void *nav;           /* 0x54 */
    SensorDogVars *vars; /* 0x58 */
    char pad_5C[0x14];
    float timer;         /* 0x70 */
} Moby;

typedef struct {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} SensorDogOwner;

typedef struct {
    char pad_00[4];
    SensorDogOwner *owner; /* 0x04 */
} SensorDogState_Idle;

extern int rand(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern int CanActivate__20SensorDogState_Chase(void *state);
extern void SetActiveState__12StateMachineP5State(void *machine, void *state);

/* Stands still for 12 to 37 frames. */
static __inline__ void StartWaiting(Moby *moby, SensorDogVars *vars)
{
    moby->state = 0;
    moby->timer = (int)((rand() * (1.0f / 2147483648.0f) + 0.5f) * 25.0f);
    vars->anim = 5;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 5, 0.125f, 0, 1, 0.0f);
}

void Update__19SensorDogState_Idlef(SensorDogState_Idle *self, float dt)
{
    Moby *moby = self->owner->moby;
    SensorDogVars *vars = moby->vars;

    moby->timer -= 1.0f;
    if (moby->state == 0 && CanActivate__20SensorDogState_Chase(vars->chase_state)) {
        SetActiveState__12StateMachineP5State(vars->machine, vars->chase_state);
    } else if (moby->state == 0 && moby->timer <= 0.0f) {
        moby->state = 1;
        vars->anim = 4;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 4, 0.125f, 0, 1, 0.0f);
    } else if (moby->state == 1 && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        StartWaiting(moby, vars);
    }
}
