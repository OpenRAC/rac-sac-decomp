/* ZillaBot_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 792 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies damage to the giant robot: ignores it in the protected modes, takes it off
 * the health, flashes the body and picks the death, stagger or knock-back reaction.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    void *state;                    /* 0x58 */
} Moby;

typedef struct ZillaBotState {
    float health;                   /* 0x000 */
    char pad_004[0x130];
    VEC3 hitDirection;              /* 0x134 */
    char pad_140[0x20];
    float maxHealth;                /* 0x160 */
    char pad_164[0x20];
    float knockBackTimer;           /* 0x184 */
    char pad_188[0x14];
    unsigned char canDie;           /* 0x19C */
    unsigned char shielded;         /* 0x19D */
    unsigned char stage;            /* 0x19E */
    char pad_19F[0xD];
    unsigned char knockedBack;      /* 0x1AC */
    char pad_1AD;
    unsigned char invulnerable;     /* 0x1AE */
} ZillaBotState;

typedef struct SoundHandle SoundHandle;
typedef struct MobyFlashParams MobyFlashParams;

extern Moby *D_L05_00203554;
extern const SoundHandle D_L05_00336C70;
extern const SoundHandle D_L05_00336C78;
extern const SoundHandle D_L05_00336C80;
extern const MobyFlashParams G_MobyFlash_DefaultParams;

extern void func_L05_0D1C00(Moby *self, int mode);
extern void MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(Moby *moby, unsigned int color,
                                                           const MobyFlashParams *params,
                                                           unsigned char restart);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SoundHandle *sound, const VEC3 *pos, float volume, float pitch, int a, float b,
    float c, float d);

static __inline__ const float *MaxRef(const float *a, const float *b)
{
    return *a > *b ? a : b;
}

static __inline__ float Max(float a, float b)
{
    return *MaxRef(&a, &b);
}

/* Horizontal offset between two points; the height is left alone. */
static __inline__ void VEC_SubXZ(VEC3 *dst, const VEC3 *a, const VEC3 *b)
{
    dst->x = a->x - b->x;
    dst->z = a->z - b->z;
}

static __inline__ int IsBlast(int type)
{
    return type == 2;
}

/* Blasts do not stagger the robot in its second stage. */
static __inline__ int CanStagger(const ZillaBotState *state, int type)
{
    return !(IsBlast(type) && state->stage == 1);
}

int ZillaBot_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *position,
    const VEC4 *direction, Moby *source)
{
    ZillaBotState *state = D_L05_00203554->state;

    if (state->invulnerable || self->mode == 7 || self->mode == 8 || self->mode == 12 ||
        self->mode == 6)
        return 0;
    if (state->shielded && type == 2)
        return 0;
    if (self->mode == 10 && self->phase == 0)
        return 0;

    state->health -= damage;
    state->health = Max(state->health, 0.0f);
    MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(self, 0xFF0000FF, &G_MobyFlash_DefaultParams,
                                                   0);
    if (state->canDie == 1 && state->health <= 0.0f) {
        state->health = 0.0f;
        func_L05_0D1C00(self, 12);
        return 3;
    }

    if (strength == 3 || (state->stage == 0 && state->health <= state->maxHealth * 0.575f)) {
        if (self->mode != 4 && self->mode != 11) {
            unsigned char stagger = CanStagger(state, type);

            if (stagger) {
                SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                    &D_L05_00336C80, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                func_L05_0D1C00(self, 4);
                return 2;
            }
        }
    } else if (type == 2) {
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
            &D_L05_00336C70, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        if (self->mode != 5 && self->mode != 1 && state->stage != 1) {
            VEC_SubXZ(&state->hitDirection, &source->pos, &self->pos);
            if (strength == 1) {
                if (state->knockBackTimer <= 0.0f) {
                    func_L05_0D1C00(self, 5);
                    state->knockedBack = 1;
                    state->knockBackTimer = 3.0f;
                } else {
                    state->knockedBack = 0;
                }
            } else if (strength == 2) {
                if (state->knockedBack)
                    func_L05_0D1C00(self, 5);
            }
        }
    } else {
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
            &D_L05_00336C78, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }
    return 2;
}
