/* LEDGEGRAB_Start__FP7RATCHET -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a ledge grab: plays the grab animation, puts the weapon away, records
 * the heights of the climb, clears the turn velocity and resets the
 * spring of the grab.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct SPRING_F {
    float value;                    /* 0x00 */
    float target;                   /* 0x04 */
    int unk_08;                     /* 0x08 */
    float unk_0C;                   /* 0x0C */
    float unk_10;                   /* 0x10 */
    float unk_14;                   /* 0x14 */
} SPRING_F;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                 /* 0x48 */
} Moby;

typedef struct RATCHET {
    char pad_000[0x34];
    float height;                   /* 0x034 */
    char pad_038[0xC0];
    VEC4 rotation;                  /* 0x0F8 */
    VEC4 targetRotation;            /* 0x108 */
    VEC4 turnVelocity;              /* 0x118 */
    char pad_128[0xC];
    float unk_134;                  /* 0x134 */
    float unk_138;                  /* 0x138 */
    float unk_13C;                  /* 0x13C */
    char pad_140[0x24];
    float unk_164;                  /* 0x164 */
    char pad_168[0xF8];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x158];
    int anim;                       /* 0x3BC */
    char pad_3C0[0x6FA];
    unsigned short substate;        /* 0xABA */
    char pad_ABC[0x184];
    VEC4 grabRotation;              /* 0xC40 */
    char pad_C50[0x30];
    int unk_C80;                    /* 0xC80 */
    float startHeight;              /* 0xC84 */
    float hangHeight;               /* 0xC88 */
    float duration;                 /* 0xC8C */
    float time;                     /* 0xC90 */
    float ledgeHeight;              /* 0xC94 */
    float unk_C98;                  /* 0xC98 */
    float unk_C9C;                  /* 0xC9C */
    SPRING_F spring;                /* 0xCA0 */
} RATCHET;

extern VEC4 G_ZeroVector;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void PLAYER_ShowPlayerWeapon__FP6PLAYERb(RATCHET *player, int show);
extern void GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(SPRING_F *spring, float value, float a, float b, float limit);

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

void LEDGEGRAB_Start__FP7RATCHET(RATCHET *self)
{
    self->substate = 1;
    self->unk_C80 = 1;
    self->anim = 27;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 27, 0.1f, 0, 1, 0.0f);
    self->moby->anim->speed = 1.1f;
    self->startHeight = self->height;
    self->hangHeight = self->ledgeHeight - 1.44f;
    self->duration = 10.0f;
    self->time = 0.0f;
    PLAYER_ShowPlayerWeapon__FP6PLAYERb(self, 0);
    Copy(&self->grabRotation, &self->rotation);
    self->unk_164 = 0.0f;
    self->unk_13C = 0.0f;
    self->unk_134 = 0.0f;
    self->unk_138 = 0.0f;
    Copy(&self->targetRotation, &self->rotation);
    Copy(&self->turnVelocity, &G_ZeroVector);
    self->unk_C9C = 60.0f;
    self->unk_C98 = (self->unk_C98 - 0.5f) / self->duration;
    GAMEUTIL_InitSpring_F__FP8SPRING_Fffff(&self->spring, 0.0f, 0.3f, 0.2f, 10000.0f);
}
