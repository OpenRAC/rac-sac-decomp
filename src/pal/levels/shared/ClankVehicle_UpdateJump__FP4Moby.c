/* ClankVehicle_UpdateJump__FP4Moby -- 260 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Starts a jump when the button is pressed on the ground, then eases the
 * vehicle's gravity and applies it to the vertical speed.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
struct Moby;

typedef struct PLAYER {
    char pad_00[0x94];
    unsigned int buttons;                   /* 0x94 */
    unsigned int pressed;                   /* 0x98 */
    float stickX;                           /* 0x9C */
    float stickY;                           /* 0xA0 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

typedef struct JumpConfig {
    char pad_00[0x7C];
    float gravityHeld;                      /* 0x7C */
    float gravity;                          /* 0x80 */
    float jumpSpeed;                        /* 0x84 */
} JumpConfig;

typedef struct Vehicle {
    char pad_00[0x1E];
    unsigned char onGround;                 /* 0x1E */
    char pad_1F[0x29];
    float velocityY;                        /* 0x48 */
    char pad_4C[4];
    float jumpVelocity;                     /* 0x50 */
    char pad_54[0x14];
    float gravity;                          /* 0x68 */
    float gravityRate;                      /* 0x6C */
    char pad_70[4];
    int flags;                              /* 0x74 */
    char pad_78[0x74];
    const JumpConfig *config;               /* 0xEC */
} Vehicle;

typedef struct Moby {
    char pad_00[0x58];
    Vehicle *state;                         /* 0x58 */
} Moby;

/* Critically damped spring towards a target. */
static __inline__ void Spring(float *value, float *rate, float target, float omega, float decay)
{
    float delta = *value - target;
    float step = (*rate + delta * omega) * decay;
    float offset = step + delta * decay;

    *value = offset + target;
    *rate = step - offset * omega;
}

void ClankVehicle_UpdateJump__FP4Moby(Moby *moby)
{
    Vehicle *v = moby->state;
    PLAYER *player = g_pActivePlayer;

    if (v->onGround && (player->pressed & 0x80) && !(v->flags & 5)) {
        v->onGround = 0;
        v->jumpVelocity = v->config->jumpSpeed;
        v->gravity = v->config->gravityHeld;
        v->gravityRate = 0.0f;
    }
    if (!v->onGround) {
        float target = v->config->gravity;

        if (v->jumpVelocity > 0.0f && (player->buttons & 0x80))
            target = v->config->gravityHeld;
        Spring(&v->gravity, &v->gravityRate, target, 1000.0f * (1.0f / 25.0f), 3.3382299e-15f);
        v->jumpVelocity -= v->gravity;
        if (v->jumpVelocity < -25.0f * (1.0f / 25.0f))
            v->jumpVelocity = -25.0f * (1.0f / 25.0f);
    }
    v->velocityY += v->jumpVelocity;
}
