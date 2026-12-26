/* Begin__14AlertDefensive -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the defensive state: plays the walk animation and sends the guard to
 * a random point inside the trigger collection.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct SpringParams {
    float stiffness;                /* 0x00 */
    float damping;                  /* 0x04 */
} SpringParams;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turnSpring;        /* 0x0C */
} NavigateParams;

typedef struct Navigate {
    char pad_00[8];
    float turnSpeed;                /* 0x08 */
    float turnAngle;                /* 0x0C */
} Navigate;

struct Alert_Config;

typedef struct Alert_Data {
    char pad_00[8];
    float targetX;                  /* 0x08 */
    float targetZ;                  /* 0x0C */
} Alert_Data;

typedef struct AlertDefensiveConfig {
    unsigned int moveAnim;          /* 0x00 */
    unsigned int guardAnim;         /* 0x04 */
    NavigateParams *navigateParams; /* 0x08 */
} AlertDefensiveConfig;

typedef struct AlertDetection {
    Alert_Data *data;               /* 0x00 */
    struct Alert_Config *config;    /* 0x04 */
    Moby *sensor;                   /* 0x08 */
} AlertDetection;

/* What the state is doing: walking to its post, turning, or on guard. */
typedef struct AlertDefensiveData {
    int phase;                      /* 0x00 */
} AlertDefensiveData;

typedef struct StateMachine {
    char pad_00[0xC];
    AlertDefensiveData *stateData;  /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct AlertDefensive {
    int field_00;
    StateMachine *machine;          /* 0x04 */
    int field_08;
    AlertDefensiveConfig *config;   /* 0x0C */
    AlertDetection *detection;      /* 0x10 */
    Navigate *navigate;             /* 0x14 */
    Moby *posts;                    /* 0x18 */
    unsigned char detects;          /* 0x1C */
} AlertDefensive;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void TriggerCollection_GetRandomPointInside__FP4MobyP4VEC3(Moby *collection, VEC3 *point);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);

void Begin__14AlertDefensive(AlertDefensive *self)
{
    VEC4 point;

    self->machine->stateData->phase = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, self->config->moveAnim, 0.125f, 0, 1, 0.0f);
    point.w = 1.0f;
    TriggerCollection_GetRandomPointInside__FP4MobyP4VEC3(self->posts, (VEC3 *)&point);
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, (VEC3 *)&point, 0);
}
