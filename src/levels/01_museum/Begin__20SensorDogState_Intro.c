/* Begin__20SensorDogState_Intro -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the sensor dog's entrance: its animation is played faster than normal and
 * moves the dog.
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
    int path;                   /* 0x10 */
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
    void *nav;           /* 0x54 */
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

extern void AnimTranslator_Start__FP14AnimTranslatorb(AnimTranslator *translator, int restart);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);

void Begin__20SensorDogState_Intro(SensorDogState_Intro *self)
{
    Moby *moby = self->owner->moby;
    SensorDogVars *vars = moby->vars;

    AnimTranslator_Start__FP14AnimTranslatorb(&vars->translator, 1);
    moby->anim->speed = 2.667f;
    vars->anim = 6;
    MOBY_SnapMobyAnim__FP4MobyUif(moby, 6, 0.0f);
}
