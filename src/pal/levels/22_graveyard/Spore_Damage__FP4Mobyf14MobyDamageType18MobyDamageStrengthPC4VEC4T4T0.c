/* Spore_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 464 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Handles a hit on the spore: one kind of attacker pushes it away from its
 * target, any other takes health from it and starts its death when none is left.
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

typedef struct SoundHandle {
    unsigned char c[8];
} SoundHandle;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} MobyAnim;

typedef struct SporeState {
    float health;                   /* 0x00 */
    char pad_04[0x1C];
    VEC3 push;                      /* 0x20 */
    unsigned char pushed;           /* 0x2C */
} SporeState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    int unk_3C;
    MobyType *type;                 /* 0x40 */
    int unk_44;
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    SporeState *state;              /* 0x58 */
} Moby;

extern SoundHandle D_L22_003C2B30;
extern float sqrtf(float x);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound,
    float volume, float pitch, int a, float distance, unsigned char b, int c);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float speed);

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

/* Scales the ground part of a vector to a length; a vector without one leaves the output alone. */
static __inline__ void SetFlatLength(VEC3 *out, const VEC3 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 9.5367431640625e-07f) {
        return;
    }
    scale = length / sqrtf(scale);
    out->x = scale * v->x;
    out->z = scale * v->z;
}

int Spore_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type,
    int strength, const VEC4 *pos, const VEC4 *dir, Moby *attacker)
{
    SporeState *state = self->state;

    if (attacker != 0 && attacker->type->id == 0xE48DBA64) {
        const VEC3 *target = ENEMYTARGET_GetTargetPos__FUi(0);
        VEC3 away;

        away.x = self->pos.x - target->x;
        away.z = self->pos.z - target->z;
        away.y = 0.0f;
        SetFlatLength(&away, &away, 1.0f);
        state->pushed = 1;
        Scale(&state->push, &away, 10.0f * (1.0f / 25.0f));
        return 1;
    }
    state->health -= damage;
    if (MOBY_GetMobyAnim__FPC4Moby(self) != 1 && state->health <= 0.0f) {
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L22_003C2B30, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 1, 0.125f, 0, 1, 37.0f * (1.0f / 25.0f));
        self->anim->speed = 1.5f;
        return 3;
    }
    return 2;
}
