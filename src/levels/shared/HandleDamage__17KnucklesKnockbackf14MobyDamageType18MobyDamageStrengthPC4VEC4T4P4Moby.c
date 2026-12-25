/* HandleDamage__17KnucklesKnockbackf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 596 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reacts to a knuckle hit: takes the damage off the health, starts the matching
 * animation, enters this state and throws the enemy back or launches it.
 * Returns -1 for other damage, 2 for a hit and 3 for a deadly one; a hit
 * while this state is already active returns 2 and changes nothing.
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
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct LaunchAnims {
    unsigned char start; /* 0x00 */
    unsigned char loop; /* 0x01 */
    unsigned char land; /* 0x02 */
    unsigned char blend; /* 0x03, in hundredths of a second */
} LaunchAnims;

typedef struct Collision {
    char pad_00[0x3C];
    unsigned int flags; /* 0x3C */
} Collision;

typedef struct MobyType {
    char pad_00[0x10];
    Collision *collision; /* 0x10 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    MobyType *type; /* 0x40 */
    char pad_44[0x14];
    float *health; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct KnockbackSettings {
    LaunchAnims anims[2]; /* 0x00, normal and deadly hit */
    char pad_08[0x10];
    const float *speeds; /* 0x18 */
    const float *heights; /* 0x1C */
    unsigned char slideOnKill; /* 0x20 */
} KnockbackSettings;

typedef struct StateMachine {
    char pad_00[0x4];
    struct State *current; /* 0x04 */
    char pad_08[0x8];
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct KnucklesKnockback {
    char pad_00[0x4];
    StateMachine *machine; /* 0x04 */
    void *vtbl; /* 0x08 */
    const KnockbackSettings *settings; /* 0x0C */
    char motion[0x28]; /* 0x10 */
    unsigned char finished; /* 0x38 */
    unsigned char killed; /* 0x39 */
    unsigned char animPhase; /* 0x3A */
} KnucklesKnockback;

struct KnockbackData;
struct Launch;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, struct State *state);
extern void Knockback_Start__FP13KnockbackDataP4MobyffPC4VEC4T4T1PUcG11LaunchAnims(
    struct KnockbackData *data, Moby *moby, float speed, float height, const VEC4 *point, const VEC4 *direction,
    Moby *attacker, unsigned char *phase, LaunchAnims anims);
extern void Launch_Start__FP6LaunchPC7MATRIX4ffPC4VEC4T4P4Moby(
    struct Launch *launch, const MATRIX4 *matrix, float speed, float height, const VEC4 *point, const VEC4 *direction,
    Moby *attacker);

static __inline__ float *GetHealth(const Moby *moby)
{
    if (moby->type->collision->flags & 0x4000) {
        return moby->health;
    }
    return 0;
}

static __inline__ int TakeDamage(float *health, float damage)
{
    *health -= damage;
    return *health <= 0.0f;
}

static __inline__ void PlayStart(Moby *moby, unsigned char *phase, LaunchAnims anims)
{
    *phase = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anims.start, (float)anims.blend * 0.01f, 0, 1, 0.0f);
}

int HandleDamage__17KnucklesKnockbackf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    KnucklesKnockback *self, float damage, int type, int strength, const VEC4 *point, const VEC4 *direction, Moby *attacker)
{
    Moby *moby = self->machine->moby;
    float *health = GetHealth(moby);
    const LaunchAnims *anims;
    unsigned char *phase;
    unsigned char killed;
    LaunchAnims current;

    if (type != 18) {
        return -1;
    }
    if (self->machine->current == (struct State *)self) {
        return 2;
    }
    killed = TakeDamage(health, damage);
    self->killed = killed;
    anims = self->killed ? &self->settings->anims[1] : &self->settings->anims[0];
    if (self->killed) {
        moby->flags |= 8;
    }
    phase = 0;
    if (anims->loop == anims->start || anims->land == anims->start) {
        self->animPhase = 0xFF;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anims->start, 0.125f, 0, 1, 0.0f);
    } else {
        self->animPhase = 0;
        phase = &self->animPhase;
    }
    SetActiveState__12StateMachineP5State(self->machine, (struct State *)self);
    if (!self->killed || self->settings->slideOnKill) {
        const float *speeds = self->settings->speeds;
        const float *heights = self->settings->heights;

        current = *anims;
        Knockback_Start__FP13KnockbackDataP4MobyffPC4VEC4T4T1PUcG11LaunchAnims(
            (struct KnockbackData *)self->motion, moby, speeds[strength], heights[strength], point, direction, attacker, phase, current);
    } else {
        Launch_Start__FP6LaunchPC7MATRIX4ffPC4VEC4T4P4Moby(
            (struct Launch *)self->motion, &moby->matrix, self->settings->speeds[strength],
            self->settings->heights[strength], point, direction, attacker);
        if (phase != 0) {
            PlayStart(moby, phase, *anims);
        }
    }
    return self->killed ? 3 : 2;
}
