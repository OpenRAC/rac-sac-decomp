/* Begin__10BasicMelee -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the attack animation and resets the attack timers and the movement.
 */

typedef struct Moby Moby;

typedef struct MeleeContent {
    float timer;                /* 0x00 */
    float duration;             /* 0x04 */
    int hits;                   /* 0x08 */
} MeleeContent;

typedef struct StateMachine {
    char pad_00[0xC];
    MeleeContent *content;                /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct MeleeConfig {
    int attackAnim;             /* 0x00 */
    char pad_04[0x30];
    float duration;             /* 0x34 */
} MeleeConfig;

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct MeleeMove {
    float x;                    /* 0x00 */
    float z;                    /* 0x04 */
} MeleeMove;

typedef struct BasicMelee {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
    const void *vtable;         /* 0x08 */
    MeleeConfig *config;        /* 0x0C */
    char pad_10[4];
    MeleeMove *move;            /* 0x14 */
} BasicMelee;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern Vec3 g_zeroVec3;

static __inline__ void SetMove(MeleeMove *move, const Vec3 *velocity)
{
    move->x = velocity->x;
    move->z = velocity->z;
}

void Begin__10BasicMelee(BasicMelee *self)
{
    MeleeContent *content = self->machine->content;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, self->config->attackAnim, 0.125f, 0, 1, 0.0f);
    content->timer = 0.0f;
    content->duration = self->config->duration;
    SetMove(self->move, &g_zeroVec3);
    content->hits = 0;
}
