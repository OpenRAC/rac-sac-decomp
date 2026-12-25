/* Update__12GBM_GoToIdlef -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the bot about the vertical axis towards the direction its target faces.
 */

typedef struct SpringParams SpringParams;

typedef struct BotParams {
    char pad_00[0x08];
    float turnSpeed;            /* 0x08 */
    float turnAngle;            /* 0x0C */
} BotParams;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct Controller Controller;
typedef struct Moby Moby;

struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    char pad_44[0x45 - 0x44];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x54 - 0x46];
    BotParams *params;          /* 0x54 */
    Controller *controller;     /* 0x58 */
};

struct Controller {
    char pad_00[0x88];
    Moby *target;               /* 0x88 */
};

typedef struct StateMachine {
    char pad_00[0x0C];
    void *data;                      /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GBM_GoToIdle {
    char pad_00[0x04];
    StateMachine *machine;      /* 0x04 */
} GBM_GoToIdle;

extern const SpringParams D_L20_0023E208;
extern void GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(
    void *matrix, float *speed, float *angle, const VEC4 *direction, const SpringParams *spring);

void Update__12GBM_GoToIdlef(GBM_GoToIdle *self, float dt)
{
    Moby *moby = self->machine->moby;
    BotParams *params = moby->params;
    Controller *controller = moby->controller;

    GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(
        moby, &params->turnSpeed, &params->turnAngle, &controller->target->forward, &D_L20_0023E208);
}
