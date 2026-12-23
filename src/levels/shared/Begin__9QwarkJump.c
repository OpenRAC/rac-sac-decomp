/* Begin__9QwarkJump -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a jump: restores the movement spring, turned around when he was moving
 * backwards, plays the animation and uses up the button press.
 */

typedef struct Moby Moby;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct SPRING_V4 {
    VEC4 value;                             /* 0x00 */
    VEC4 target;                            /* 0x10 */
    VEC4 velocity;                          /* 0x20 */
    float unk_30[3];                        /* 0x30 */
} SPRING_V4;

typedef struct StateMachine StateMachine;

typedef struct State {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct Qwark {
    char pad_000[0x98];
    unsigned int pressed;                   /* 0x98 */
    char pad_09C[0x14];
    float verticalSpeed;                    /* 0xB0 */
    char pad_0B4[8];
    SPRING_V4 moveSpring;                   /* 0xBC */
    SPRING_V4 savedSpring;                  /* 0xF8 */
    char pad_134[0x260 - 0x134];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x3BC - 0x264];
    int moveAnim;                           /* 0x3BC */
    char pad_3C0[0xAB4 - 0x3C0];
    float lift;                             /* 0xAB4 */
} Qwark;

struct StateMachine {
    char pad_00[0xC];
    unsigned char *jumpReleased;            /* 0x0C */
    Qwark *owner;                           /* 0x10 */
};

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short altControls;             /* 0x42 */
} GlobalVars;

typedef struct GlobalVarsRef {
    GlobalVars *instance;
} GlobalVarsRef;

extern GlobalVarsRef pGV;

extern void GU_CopySpring_V4__FP9SPRING_V4T0b(SPRING_V4 *dst, SPRING_V4 *src, int copyAll);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void Negate(VEC4 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

void Begin__9QwarkJump(State *self)
{
    Qwark *owner = self->machine->owner;

    *self->machine->jumpReleased = 0;
    owner->lift = 0.008f;
    GU_CopySpring_V4__FP9SPRING_V4T0b(&owner->moveSpring, &owner->savedSpring, 0);
    if (owner->moveAnim == 16) {
        Negate(&owner->moveSpring.value);
        Negate(&owner->moveSpring.target);
        Negate(&owner->moveSpring.velocity);
    }
    owner->moveAnim = 3;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(owner->moby, 3, 0.15f, 0, 1, 0.0f);
    owner->verticalSpeed = 0.25f;
    owner->pressed &= ~0x80;
    if (pGV.instance->altControls != 0) {
        owner->pressed &= ~0x100;
    }
}
