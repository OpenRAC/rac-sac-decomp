/* GetDesiredState__23SensorDogState_JumpDown -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the jump until the last part of its animation is over; then the sensor dog
 * is put on valid ground and goes over to the chase if it can, or to idling.
 * The result of the ground check is not used.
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

typedef struct Navigate Navigate;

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
    Navigate *nav;       /* 0x54 */
    SensorDogVars *vars; /* 0x58 */
} Moby;

/* What the jump keeps while it lasts. */
typedef struct {
    char pad_00[0xC];
    int point; /* 0x0C */
} JumpDownData;

typedef struct {
    char pad_00[0xC];
    JumpDownData *data; /* 0x0C */
    Moby *moby; /* 0x10 */
} SensorDogOwner;

typedef struct {
    char pad_00[4];
    SensorDogOwner *owner; /* 0x04 */
} SensorDogState_JumpDown;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *nav, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern int CanActivate__20SensorDogState_Chase(void *state);

void *GetDesiredState__23SensorDogState_JumpDown(SensorDogState_JumpDown *self)
{
    Moby *moby = self->owner->moby;
    JumpDownData *data = self->owner->data;
    Navigate *nav = moby->nav;
    SensorDogVars *vars = moby->vars;

    if (data->point != 3 || !MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
        return self;
    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(nav, &moby->pos, 0, 5);
    if (CanActivate__20SensorDogState_Chase(vars->chase_state))
        return vars->chase_state;
    return vars->idle_state;
}
