/* Chuunin_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles a hit on the enemy: spoils a skill point when another kind of object hit it,
 * kills a clone at once, else takes the damage off the health and starts the death or
 * knockback reaction. Returns the kind of hit that was applied.
 * The test of the damage result is a small predicate: the retail code itself forms its
 * answer as a value before it branches.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Navigate Navigate;
typedef struct LaunchAnims LaunchAnims;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct BasicGetHit {
    char pad_00[0x18];
} BasicGetHit;

typedef struct ChuuninContent {
    float health;                   /* 0x000 */
    char pad_04[0x1C];
    StateMachine machine;           /* 0x020 */
    char pad_34[0xA0];
    BasicGetHit getHit;             /* 0x0D4 */
    BasicGetHit death;              /* 0x0EC */
} ChuuninContent;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
    char pad_34[0x17];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[1];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    Navigate *navigate;             /* 0x54 */
    ChuuninContent *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct SkillPointTempData {
    char pad_00[0xE];
    unsigned char ninjaKills;       /* 0x0E */
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;
extern const float D_L04_002CB5A8[];
extern const LaunchAnims D_L04_002CB5F0;

extern int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(StateMachine *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *source);
extern void Chuunin_KillClone__FP4Mobyb(Moby *self, int notifyParent);
extern int CanActivate__11BasicGetHit(const BasicGetHit *self);
extern void StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(BasicGetHit *self, Navigate *navigate, float height, float speed, float time, const VEC4 *position, const VEC4 *direction, Moby *source, const LaunchAnims *anims);

static __inline__ int WasHandled(int result)
{
    return result != -1;
}

int Chuunin_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *source)
{
    Navigate *navigate = self->navigate;
    ChuuninContent *content = self->state;
    int result;

    if (self->flags & 8) {
        return 0;
    }
    if (source != 0 && source->type->category != 9 && source->type->id != 0x422D8F0B) {
        if (g_skillPointTempData.ninjaKills > 0 && g_skillPointTempData.ninjaKills < 64) {
            g_skillPointTempData.ninjaKills = 0x80;
        }
    }

    result = HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(&content->machine, damage, type, strength, position, direction, source);
    if (WasHandled(result)) {
        return self->mode == 4 ? 1 : result;
    }
    if (self->mode == 4) {
        Chuunin_KillClone__FP4Mobyb(self, 1);
        return 1;
    }

    content->health -= damage;
    if (content->health <= 0.0f) {
        StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(&content->death, navigate, 1.0f, D_L04_002CB5A8[strength], 0.15f, position, direction, source, &D_L04_002CB5F0);
        return 3;
    }
    if (CanActivate__11BasicGetHit(&content->getHit)) {
        StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(&content->getHit, navigate, 1.0f, D_L04_002CB5A8[strength], 0.15f, position, direction, source, 0);
    }
    return 2;
}
