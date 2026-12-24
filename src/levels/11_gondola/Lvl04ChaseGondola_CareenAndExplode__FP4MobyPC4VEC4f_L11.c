/* Lvl04ChaseGondola_CareenAndExplode__FP4MobyPC4VEC4f -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the fall of a gondola: hurts what is near it, destroys the ammo powerups
 * near it and stops one of its two sounds.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    struct GondolaParams *params;   /* 0x54 */
    struct GondolaState *state;     /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;        /* 0x00 */
    char pad_04[0x10];
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct GondolaState {
    WorldGridTransientLink link;    /* 0x00 */
    Moby *unk_18;                   /* 0x18 */
    struct Curve *curve;            /* 0x1C */
    char pad_20[0xC];
    float speed;                    /* 0x2C */
    float effectTimer;              /* 0x30 */
    char pad_34[0x4];
    VEC3 velocity;                  /* 0x38 */
    VEC3 riderVelocity;             /* 0x44 */
    char pad_50[0xC];
    VEC4 careenDirection;           /* 0x5C */
    unsigned char effectOn;         /* 0x6C */
    char pad_6D[0x3];
    int careenSound;                /* 0x70 */
    int moveSound;                  /* 0x74 */
} GondolaState;

extern int G_invalidSoundHandle;
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(
    const VEC3 *pos, float radius, float damage, Moby *moby, unsigned int damageId,
    unsigned int damageFlags, unsigned int damageAmount, int type, int strength,
    unsigned int extra);
extern void PowerupAmmo_DestroyInSphere__FPC4VEC3fb(const VEC3 *pos, float radius, int flag);

void Lvl04ChaseGondola_CareenAndExplode__FP4MobyPC4VEC4f(Moby *self, const VEC4 *hitPos, float damage)
{
    GondolaState *state = self->state;

    self->mode = 1;
    self->timer = 0.0f;
    GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(
        (const VEC3 *)&self->matrix.pos, 6.131f, 1.0f, self, 0x69, 1, 0x30, 13, 2, 0);
    PowerupAmmo_DestroyInSphere__FPC4VEC3fb((const VEC3 *)&self->matrix.pos, 6.131f, 1);
    if (state->careenSound != G_invalidSoundHandle) {
        MOBY_StopSound__FUi(state->careenSound);
        state->careenSound = G_invalidSoundHandle;
    }
}
