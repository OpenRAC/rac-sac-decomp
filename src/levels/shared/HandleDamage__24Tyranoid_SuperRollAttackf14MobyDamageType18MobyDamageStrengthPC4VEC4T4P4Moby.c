/* HandleDamage__24Tyranoid_SuperRollAttackf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the super roll is the current attack the tyranoid takes no damage;
 * an attacking creature is thrown back in a random direction instead.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;
typedef struct Creature Creature;

typedef struct CreatureVtbl {
    char pad_00[8];
    short thisOffset; /* 0x08 */
    short unk_0A;
    void (*onRepelled)(void *self, Moby *moby, const VEC4 *dir, int arg3, int arg4); /* 0x0C */
} CreatureVtbl;

struct Creature {
    int unk_00;
    CreatureVtbl *vtbl; /* 0x04 */
};

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags; /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *info; /* 0x10 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type; /* 0x40 */
    char pad_44[0x14];
    Creature *state; /* 0x58 */
};

typedef struct Tyranoid {
    int unk_00;
    void *currentAttack; /* 0x04 */
} Tyranoid;

typedef struct Tyranoid_SuperRollAttack {
    int unk_00;
    Tyranoid *owner; /* 0x04 */
} Tyranoid_SuperRollAttack;

#define PI 3.14159274f
#define RAND_SPREAD(limit) (rand() * (2.0f * (limit) * (1.0f / 2147483648.0f)) - (limit))

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ Creature *GetCreature(Moby *moby)
{
    return (moby->type->info->flags & 0x8000) ? moby->state : 0;
}

static __inline__ void SinCos(float angle, float *s, float *c)
{
    *c = cosf(angle);
    *s = sqrtf(1.0f - *c * *c);
    if (angle < 0.0f) {
        *s = -*s;
    }
}

static __inline__ void RandomDirection(VEC4 *out)
{
    float angle;
    float s;
    float c;
    float r;

    out->z = RAND_SPREAD(1.0f);
    angle = RAND_SPREAD(PI);
    SinCos(angle, &s, &c);
    r = sqrtf(1.0f - out->z * out->z);
    out->x = c * r;
    out->y = s * r;
}

int HandleDamage__24Tyranoid_SuperRollAttackf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    Tyranoid_SuperRollAttack *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir,
    Moby *attacker)
{
    if (self->owner->currentAttack != self) {
        return -1;
    }
    if (attacker != 0) {
        Creature *creature = GetCreature(attacker);

        if (creature != 0) {
            VEC4 away;

            RandomDirection(&away);
            creature->vtbl->onRepelled((char *)creature + creature->vtbl->thisOffset, attacker, &away, 0, 0);
        }
    }
    return 0;
}
