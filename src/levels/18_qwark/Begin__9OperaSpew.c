/* Begin__9OperaSpew -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops the owner on the ground plane, then fires at once when the timer has
 * run out, or blends to the waiting animation.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct SpewOutput {
    int unk_00;                     /* 0x00 */
    float moveX;                    /* 0x04 */
    float moveZ;                    /* 0x08 */
    unsigned char unk_0C;           /* 0x0C */
} SpewOutput;

typedef struct StateMachine {
    char pad_00[0xC];
    SpewOutput *output;             /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct OperaSpewConfig {
    char pad_00[0x18];
    unsigned int waitAnim;          /* 0x18 */
} OperaSpewConfig;

typedef struct OperaSpew {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    const OperaSpewConfig *config;  /* 0x0C */
    char pad_10[4];
    float timer;                    /* 0x14 */
} OperaSpew;

extern VEC3 G_ZeroVector;
extern void Begin__19BasicFireProjectile(OperaSpew *self);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__9OperaSpew(OperaSpew *self)
{
    const OperaSpewConfig *config = self->config;
    SpewOutput *output = self->machine->output;

    output->moveX = G_ZeroVector.x;
    output->moveZ = G_ZeroVector.z;
    output->unk_0C = 0;
    if (self->timer <= 0.0f) {
        Begin__19BasicFireProjectile(self);
    } else {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, config->waitAnim, 0.125f, 0, 1, 0.0f);
    }
}
