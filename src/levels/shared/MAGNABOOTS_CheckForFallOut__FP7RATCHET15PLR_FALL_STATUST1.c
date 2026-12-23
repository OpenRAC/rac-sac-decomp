/* MAGNABOOTS_CheckForFallOut__FP7RATCHET15PLR_FALL_STATUST1 -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Drops the player off the magnetic surface when the ground is lost, and
 * returns whether that happened.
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

extern const float G_UpVector[4];
extern float g_plr_coll_sphr_y_ofs;
extern void MAGNABOOTS_CollisionSphere__FP7RATCHETff(RATCHET *self, float offset, float radius);

static __inline__ void Copy4(float *out, const float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
}

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ int IsHeld(int status)
{
    return status == 3;
}

static __inline__ Bool HasLostGround(RATCHET *self, int status, int magnetStatus)
{
    Bool lost;

    lost.value = status == 4 || !IsHeld(magnetStatus) || (status == 1 && self->airborne == 0);
    return lost;
}

int MAGNABOOTS_CheckForFallOut__FP7RATCHET15PLR_FALL_STATUST1(RATCHET *self, int status, int magnetStatus)
{
    if (HasLostGround(self, status, magnetStatus).value) {
        if (self->groundNormal[1] < 0.95f) {
            MAGNABOOTS_CollisionSphere__FP7RATCHETff(self, g_plr_coll_sphr_y_ofs, 0.8f);
        }
        Copy4(self->groundNormal, G_UpVector);
        self->state = 4;
        self->airborne = 2;
        self->unk_AE0 = 0;
        return 1;
    }
    return 0;
}
