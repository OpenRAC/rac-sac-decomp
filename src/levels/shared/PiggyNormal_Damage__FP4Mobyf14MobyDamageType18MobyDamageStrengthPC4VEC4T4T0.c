/* PiggyNormal_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hits a pig. A dying pig answers 3, and damage of type 9 is ignored. Any other hit kills a pig
 * that stands for nobody; a pig that an enemy was turned into hands the damage to that enemy and
 * dies with it. A pig that dies shows sparkles and, with the mod installed, explodes.
 *
 * A pig that stands for an enemy has its state read a second time; the retail code keeps that copy
 * in a register of its own. The comparison of the damage types takes both values by address. No
 * instruction shows this: it is inferred, because with a comparison by value the compiler joins the
 * two reads. The damage handler of the doppleganger needs the type by address as well.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct State { char data[0x10]; } State;
typedef struct StateMachine { char data[0x8C]; } StateMachine;
typedef struct DeathSparklesParams DeathSparklesParams;
typedef struct DeathSparklesGhostParams DeathSparklesGhostParams;
struct Moby;

typedef int (*DamageFunc)(struct Moby *self, float damage, int type, int strength, const VEC4 *position,
                          const VEC4 *direction, struct Moby *source);

typedef struct MobyInterface {
    char pad_00[0x10];
    DamageFunc damage;              /* 0x10 */
} MobyInterface;

typedef struct MobyType {
    char pad_00[0x10];
    const MobyInterface *methods;   /* 0x10 */
} MobyType;

typedef struct PiggyNormalContent {
    float health;                   /* 0x000 */
    char pad_04[0x60];
    struct Moby *parent;            /* 0x064, the enemy that was turned into this pig */
    int unk_68;                     /* 0x068 */
    int noSparkles;                 /* 0x06C */
    unsigned char disguise;         /* 0x070, the pig stands for its parent */
    char pad_71[3];
    StateMachine machine;           /* 0x074 */
    char pad_100[0x50];
    State explode;                  /* 0x150 */
} PiggyNormalContent;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45, 2: dying */
    char pad_46[0x12];
    PiggyNormalContent *state;      /* 0x58 */
} Moby;

extern const DeathSparklesParams G_dsDefaultParams;
extern const DeathSparklesGhostParams G_dsDefaultGhostParams;

extern void DeathSparkles_Spawn__FP4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams(Moby *moby, const DeathSparklesParams *params, const DeathSparklesGhostParams *ghostParams);
extern int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);

static __inline__ int IsDamageType(const int *type, const int *other)
{
    return *type == *other;
}

/* One damage type does nothing to a pig. */
static __inline__ int CanBeHurt(int type)
{
    int ignored = 9;

    return !IsDamageType(&type, &ignored);
}

/* Marks the pig as dying, with sparkles unless they were turned off. */
static __inline__ void Kill(Moby *moby, PiggyNormalContent *content)
{
    moby->mode = 2;
    if (!content->noSparkles)
        DeathSparkles_Spawn__FP4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams(moby, &G_dsDefaultParams, &G_dsDefaultGhostParams);
}

/* With the mod installed a dying pig explodes. */
static __inline__ void Explode(PiggyNormalContent *content)
{
    if (GADGET_IsModInstalled__FUiUi(8, 19))
        SetActiveState__12StateMachineP5State(&content->machine, &content->explode);
}

int PiggyNormal_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type,
                                                                                 int strength, const VEC4 *position,
                                                                                 const VEC4 *direction, Moby *source)
{
    PiggyNormalContent *state = self->state;

    if (self->mode == 2)
        return 3;
    if (CanBeHurt(type)) {
        PiggyNormalContent *content;

        if (!state->disguise) {
            Kill(self, state);
            Explode(state);
            return 3;
        }
        content = self->state;
        if (content->parent && content->parent->type->methods->damage) {
            int result = content->parent->type->methods->damage(content->parent, damage, type, strength, position, direction, self);

            if (result == 3) {
                Kill(self, content);
                content->parent = 0;
                Explode(content);
            }
            return result;
        }
        return 2;
    }
    return 1;
}
