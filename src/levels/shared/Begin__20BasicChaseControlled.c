/* Begin__20BasicChaseControlled -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the controlled chase: blends in the run animation and sets its speed.
 */

typedef struct VEC2 {
    float x;
    float z;
} VEC2;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed; /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim; /* 0x48 */
} Moby;

typedef struct State State;

typedef struct StateMachine {
    char pad_00[0x04];
    State *active;         /* 0x04 */
    char pad_08[0x04];
    void *data; /* 0x0C */
    Moby *moby;           /* 0x10 */
} StateMachine;

typedef struct BasicChaseControlledConfig {
    unsigned int anim;   /* 0x00 */
    float speed;         /* 0x04 */
    float minDistActive; /* 0x08 */
    float minDist;       /* 0x0C */
    float maxDist;       /* 0x10 */
} BasicChaseControlledConfig;

typedef struct BasicChaseControlled {
    char pad_00[0x04];
    StateMachine *machine;                    /* 0x04 */
    char pad_08[0x04];
    const VEC2 *target;                       /* 0x0C */
    const BasicChaseControlledConfig *config; /* 0x10 */
    const int *action;                        /* 0x14 */
} BasicChaseControlled;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__20BasicChaseControlled(BasicChaseControlled *self)
{
    Moby *moby = self->machine->moby;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.125f, 0, 1, 0.0f);
    moby->anim->speed = self->config->speed;
}
