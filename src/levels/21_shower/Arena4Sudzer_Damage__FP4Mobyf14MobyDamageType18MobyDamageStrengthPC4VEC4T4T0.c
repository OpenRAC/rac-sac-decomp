/* Arena4Sudzer_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * A running sudzer takes no damage itself: it pushes the enemy that hit it
 * straight away, along the ground. Always returns 0.
 *
 * As in the retail code, the height of the push direction is computed and
 * stored, then overwritten with zero before it is read.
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

typedef struct Moby Moby;
typedef struct EnemyContent EnemyContent;

typedef struct VirtualEntry {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*call)(void *self, Moby *moby, const VEC3 *direction, int c, int d); /* 0x04 */
} VirtualEntry;

struct EnemyContent {
    int unk_00;
    const VirtualEntry *vtable;     /* 0x04 */
};

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;             /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *info;                /* 0x10 */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    void *state;                    /* 0x58 */
};

enum {
    TYPE_IS_ENEMY = 0x8000
};

extern float sqrtf(float x);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x = s * v->x;
    v->y = s * v->y;
    v->z = s * v->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float length = Length(v);

    Scale(v, 1.0f / length);
}

static __inline__ EnemyContent *GetEnemyContent(const Moby *moby)
{
    EnemyContent *content = 0;

    if (moby->type->info->flags & TYPE_IS_ENEMY)
        content = moby->state;
    return content;
}

int Arena4Sudzer_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float amount, int type, int strength, const VEC4 *pos, const VEC4 *direction,
    Moby *attacker)
{
    if (self->mode == 1 && attacker != 0) {
        EnemyContent *enemy = GetEnemyContent(attacker);

        if (enemy != 0) {
            const VirtualEntry *entry;
            VEC3 away;

            Subtract(&away, &self->pos, &attacker->pos);
            away.y = 0.0f;
            Normalize(&away);
            entry = &enemy->vtable[1];
            entry->call((char *)enemy + entry->delta, attacker, &away, 0, 0);
        }
    }
    return 0;
}
