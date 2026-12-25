/* Begin__9ClankJump -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the jump: picks the strafe animation, sets the speeds, uses up the jump
 * buttons and turns the motion spring around for a backward jump.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { VEC3 v; float w; } VEC4;
typedef struct SPRING_V4 { VEC4 pos, vel, goal; char pad_30[0xC]; } SPRING_V4;

typedef struct StrafeAnimations {
    int unk_00[3];
    int backward;                   /* 0x0C */
} StrafeAnimations;

typedef struct PLAYER {
    char pad_0000[0x98];
    unsigned int pressed;           /* 0x0098 */
    char pad_009C[0x14];
    float verticalSpeed;            /* 0x00B0 */
    char pad_00B4[8];
    SPRING_V4 motion;               /* 0x00BC */
    SPRING_V4 rotation;             /* 0x00F8 */
    char pad_0134[0x288];
    int anim;                       /* 0x03BC */
    char pad_03C0[0x724];
    float field_AE4;                /* 0x0AE4 */
    char pad_0AE8[0x6D4];
    float lift;                     /* 0x11BC */
    char pad_11C0[0x31];
    unsigned char requestedMove;    /* 0x11F1 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct ClankJump {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    int unk_08;
    float released;                 /* 0x0C */
} ClankJump;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short altControls;     /* 0x42 */
} GlobalVars;

typedef struct GlobalVarsPointer {
    GlobalVars *vars;               /* 0x00 */
} GlobalVarsPointer;

extern GlobalVarsPointer pGV;
extern const StrafeAnimations D_L01_002AB498;
extern void PLAYER_SetStrafeAnimFirst__FP6PLAYERPC16StrafeAnimationsUi(PLAYER *player, const StrafeAnimations *anims, unsigned int flags);
extern void GU_CopySpring_V4__FP9SPRING_V4T0b(SPRING_V4 *dst, SPRING_V4 *src, int copyAll);

static __inline__ void Negate(VEC3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

void Begin__9ClankJump(ClankJump *self)
{
    PLAYER *player = self->machine->player;
    const StrafeAnimations *anims = &D_L01_002AB498;

    PLAYER_SetStrafeAnimFirst__FP6PLAYERPC16StrafeAnimationsUi(player, anims, 0x20);
    self->released = 0.0f;
    player->lift = 0.0031f;
    player->verticalSpeed = 0.08f;
    player->field_AE4 = 25.0f;
    player->pressed &= ~0x80;
    if (pGV.vars->altControls)
        player->pressed &= ~0x100;
    GU_CopySpring_V4__FP9SPRING_V4T0b(&player->motion, &player->rotation, 0);
    if (player->anim == anims->backward) {
        Negate(&player->motion.pos.v);
        Negate(&player->motion.vel.v);
        Negate(&player->motion.goal.v);
    }
    player->requestedMove = 0;
}
