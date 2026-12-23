/* MAGNABOOTS_UpdateMovementGeneral__FP6PLAYERP4VEC4f -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the velocity from a direction and a speed and moves the player by it.
 */

typedef struct VEC4 {
    float x, y, z, w;
} __attribute__((aligned(16))) VEC4;

typedef struct Animation {
    char pad_00[0x10];
    float speed;                            /* 0x10 */
} Animation;

typedef struct Moby {
    char pad_00[0x48];
    Animation *anim;                        /* 0x48 */
} Moby;

typedef struct RATCHET {
    VEC4 right;                             /* 0x000 */
    VEC4 up;                                /* 0x010 */
    VEC4 forward;                           /* 0x020 */
    VEC4 pos;                               /* 0x030 */
    char pad_040[0x6C];
    float velocity[4];                      /* 0x0AC */
    char pad_0BC[0x130];
    float gravity[4];                       /* 0x1EC */
    float groundNormal[4];                  /* 0x1FC */
    char pad_20C[0x54];
    Moby *moby;                             /* 0x260 */
    char pad_264[0xE0];
    int unk_344;                            /* 0x344 */
    char pad_348[0x29];
    unsigned char hasWeapon;                /* 0x371 */
    char pad_372[0x01];
    unsigned char unk_373;                  /* 0x373 */
    char pad_374[0x40];
    Moby *weapon;                           /* 0x3B4 */
    char pad_3B8[0x04];
    int animation;                          /* 0x3BC */
    char pad_3C0[0x6F6];
    unsigned short state;                   /* 0xAB6 */
    char pad_AB8[0x02];
    unsigned short substate;                /* 0xABA */
    char pad_ABC[0x24];
    int unk_AE0;                            /* 0xAE0 */
    char pad_AE4[0x24];
    int airborne;                           /* 0xB08 */
    char pad_B0C[0x1C4];
    float jumpVelocity[4];                  /* 0xCD0 */
    unsigned int nextSubstate;              /* 0xCE0 */
} RATCHET;

static __inline__ void Add3(float *out, const float *in)
{
    out[0] = out[0] + in[0];
    out[1] = out[1] + in[1];
    out[2] = out[2] + in[2];
}

void MAGNABOOTS_UpdateMovementGeneral__FP6PLAYERP4VEC4f(RATCHET *self, const VEC4 *direction, float speed)
{
    self->velocity[0] = direction->x * speed;
    self->velocity[1] = direction->y * speed;
    self->velocity[2] = direction->z * speed;
    self->velocity[3] = 0.0f;
    Add3(&self->pos.x, self->velocity);
    self->pos.w = 1.0f;
}
