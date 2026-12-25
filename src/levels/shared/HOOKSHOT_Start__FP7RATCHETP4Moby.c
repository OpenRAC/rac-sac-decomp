/* HOOKSHOT_Start__FP7RATCHETP4Moby -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the hookshot on a target moby: starts animation 0x39, resets the
 * hookshot fields of the player and ties the gun to its owner.
 */

typedef struct Moby Moby;
typedef struct Ratchet Ratchet;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                /* 0x10 */
    char pad_14[0xB0 - 0x14];
    void (*update)(Moby *moby); /* 0xB0 */
    char pad_B4[0xB8 - 0xB4];
    Ratchet *owner;             /* 0xB8 */
} MobyAnim;

struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;             /* 0x48 */
};

struct Ratchet {
    char pad_000[0x260];
    Moby *moby;                 /* 0x260 */
    char pad_264[0x3B4 - 0x264];
    Moby *gun;                  /* 0x3B4 */
    char pad_3B8[0x3BC - 0x3B8];
    int anim;                   /* 0x3BC */
    char pad_3C0[0xABA - 0x3C0];
    unsigned short substate;    /* 0xABA */
    char pad_ABC[0xBEC - 0xABC];
    unsigned int pendingState;  /* 0xBEC */
    char pad_BF0[0xC00 - 0xBF0];
    Moby *target;               /* 0xC00 */
    float unk_C04;              /* 0xC04 */
    float unk_C08;              /* 0xC08 */
    char pad_C0C[0xC3C - 0xC0C];
    unsigned char fired;        /* 0xC3C */
    unsigned char unk_C3D;      /* 0xC3D */
};

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void HOOKSHOT_Start__FP7RATCHETP4Moby(Ratchet *self, Moby *target)
{
    self->anim = 0x39;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0x39, 0.1f, 0, 1, 0.0f);
    self->moby->anim->speed = 2.0f;
    self->target = target;
    self->substate = 1;
    self->fired = 0;
    self->unk_C3D = 0;
    self->pendingState = 0;
    self->gun->anim->update = 0;
    self->gun->anim->owner = self;
    self->unk_C04 = 0.0f;
    self->unk_C08 = 0.0f;
}
