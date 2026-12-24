/* Begin__9LedgeGrab -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the ledge grab: plays the grab animation, hides the weapon, stops the player's
 * turning and prepares the pull up to the ledge and the spring that follows it.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct AnimLayer {
    char pad_00[0x10];
    float speed;                            /* 0x10 */
} AnimLayer;

typedef struct Moby {
    char pad_00[0x48];
    AnimLayer *anim;                        /* 0x48 */
} Moby;

typedef struct EasedValue {
    float value;                            /* 0x00 */
    float target;                           /* 0x04 */
    float speed;                            /* 0x08 */
} EasedValue;

typedef struct PLAYER {
    char pad_00[0x34];
    float height;                           /* 0x034 */
    char pad_38[0xC0];
    VEC4 rotation;                          /* 0x0F8 */
    VEC4 targetRotation;                    /* 0x108 */
    VEC4 rotationSpeed;                     /* 0x118 */
    char pad_128[0x0C];
    EasedValue moveSpeed;                   /* 0x134 */
    char pad_140[0x24];
    float field_164;                        /* 0x164 */
    char pad_168[0xF8];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x10F];
    unsigned char field_373;                /* 0x373 */
    char pad_374[0x48];
    unsigned int currentAnim;               /* 0x3BC */
} PLAYER;

typedef struct SPRING_F {
    float field_00[6];
} SPRING_F;

typedef struct LedgeGrabVars {
    VEC4 rotation;                          /* 0x00 */
    int substate;                           /* 0x10 */
    int nextSubstate;                       /* 0x14 */
    float startHeight;                      /* 0x18 */
    float climb;                            /* 0x1C */
    float pullFrames;                       /* 0x20 */
    float pullTime;                         /* 0x24 */
    SPRING_F spring;                        /* 0x28 */
} LedgeGrabVars;

typedef struct StateMachine {
    char pad_00[0x0C];
    LedgeGrabVars *vars;                    /* 0x0C */
    PLAYER *player;                         /* 0x10 */
} StateMachine;

typedef struct LedgeGrabConfig {
    unsigned int grabAnim;                  /* 0x00 */
    char pad_04[0x20];
    float endHeight;                        /* 0x24 */
    float hangDistance;                     /* 0x28 */
} LedgeGrabConfig;

typedef struct LedgeGrab {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0x1C];
    float ledgeHeight;                      /* 0x24 */
    float distance;                         /* 0x28 */
    float delay;                            /* 0x2C */
    char pad_30[8];
    const LedgeGrabConfig *config;          /* 0x38 */
} LedgeGrab;

extern const VEC4 G_ZeroVector;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);
extern void PLAYER_ShowPlayerWeapon__FP6PLAYERb(PLAYER *player, int show);
extern void GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(SPRING_F *spring, float value, float field_2, float field_3, float limit);

static __inline__ void PlayAnim(PLAYER *player, unsigned int anim, float blend, int restart)
{
    player->currentAnim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, anim, blend, restart, 1, 0.0f);
}

static __inline__ void Copy(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

void Begin__9LedgeGrab(LedgeGrab *self)
{
    LedgeGrabVars *vars = self->machine->vars;
    PLAYER *player = self->machine->player;
    float zero = 0.0f;

    vars->substate = 1;
    vars->nextSubstate = 1;
    PlayAnim(player, self->config->grabAnim, 0.1f, 0);
    player->moby->anim->speed = 1.1f;
    vars->startHeight = player->height;
    vars->climb = self->ledgeHeight - self->config->endHeight;
    vars->pullFrames = 10.0f;
    vars->pullTime = zero;
    PLAYER_ShowPlayerWeapon__FP6PLAYERb(player, 0);
    Copy(&vars->rotation, &player->rotation);
    player->field_164 = zero;
    player->moveSpeed.speed = zero;
    player->moveSpeed.value = zero;
    player->moveSpeed.target = zero;
    Copy(&player->targetRotation, &player->rotation);
    Copy(&player->rotationSpeed, &G_ZeroVector);
    self->distance = (self->distance - self->config->hangDistance) / vars->pullFrames;
    self->delay = 60.0f;
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&vars->spring, 0.0f, 0.3f, 0.2f, 10000.0f);
    player->field_373 = 1;
}
