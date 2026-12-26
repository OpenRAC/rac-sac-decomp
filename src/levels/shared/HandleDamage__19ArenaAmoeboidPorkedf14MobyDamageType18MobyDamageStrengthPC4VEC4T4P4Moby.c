/* HandleDamage__19ArenaAmoeboidPorkedf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 700 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles a hit on an amoeboid that was turned into a pig. When it dies it
 * splits into up to two smaller amoeboids, each hurt by a part of its health.
 * The original tests the count of the twelve slots against 13 for the first
 * amoeboid, which is always true, and against 12 for the second.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef struct DamageInfo {
    int mode;                       /* 0x00 */
    float damage;                   /* 0x04 */
    int type;                       /* 0x08 */
    int strength;                   /* 0x0C */
} DamageInfo;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(Moby *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *source);   /* 0x20 */
} MobyType;

typedef struct Navigate Navigate;

typedef struct SpawnSlot {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x1C];
} SpawnSlot;

typedef struct SpawnerData {
    SpawnSlot slots[12];            /* 0x00 */
} SpawnerData;

typedef struct AmoeboidData {
    float health;                   /* 0x00 */
    char pad_04[0x1C];
    Moby *parent;                   /* 0x20 */
    char pad_24[0x7C];
    int size;                       /* 0xA0 */
} AmoeboidData;

struct Moby {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    Navigate *navigate;             /* 0x54 */
    void *data;                     /* 0x58 */
};

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ArenaAmoeboidPorked {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ArenaAmoeboidPorked;

extern DamageInfo D_L03_002DEF18;

extern int rand(void);
extern int HandleDamage__11ArenaPorkedf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(ArenaAmoeboidPorked *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *source);
extern Moby *ArenaAmoeboidMedium_Bud__FP4MobyP8NavigateT0b(Moby *moby, Navigate *navigate, Moby *parent, int flag);
extern void ArenaAmoeboidLM_AddController__FP4Moby(Moby *moby);
extern Moby *ArenaAmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0(Moby *moby, const VEC3 *from, const VEC3 *to, Navigate *navigate, Moby *parent);
extern int ArenaAmoeboidSmall_AddController__FP4Moby(Moby *moby);
extern void ArenaAmoeboidSmall_AddToGrid__FP4Moby(Moby *moby);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *navigate, VEC4 *pos, unsigned char *moved, unsigned int flags);

static __inline__ int DamageMoby(Moby *target, float damage, const DamageInfo *info, const VEC4 *position, const VEC4 *direction, Moby *source)
{
    if (target->type->damage == 0) {
        return -1;
    }
    return target->type->damage(target, damage, info->type, info->strength, position, direction, source);
}

static __inline__ float RandRange(float min, float max)
{
    return min + (max - min) * (rand() * (1.0f / 2147483648.0f));
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void CopyPosition(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ int CountSpawned(const AmoeboidData *data)
{
    const SpawnerData *spawner = data->parent->data;
    int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (spawner->slots[i].moby != 0) {
            count++;
        }
    }
    return count;
}

int HandleDamage__19ArenaAmoeboidPorkedf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(ArenaAmoeboidPorked *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *source)
{
    Moby *moby = self->machine->moby;
    AmoeboidData *data = moby->data;
    Navigate *navigate = moby->navigate;
    int result;

    if (data->size == 2 && type == 9) {
        return -1;
    }
    result = HandleDamage__11ArenaPorkedf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(self, damage, type, strength, position, direction, source);
    if (result == 3) {
        const DamageInfo *info = &D_L03_002DEF18;
        float budDamage = data->health * -0.5f;
        int i;

        for (i = 0; i < 2; i++) {
            int count = CountSpawned(data);

            if (i != 0 ? count < 12 : count < 13) {
                if (data->size == 1) {
                    Moby *bud = ArenaAmoeboidMedium_Bud__FP4MobyP8NavigateT0b(moby, navigate, data->parent, 0);

                    if (bud != 0) {
                        ArenaAmoeboidLM_AddController__FP4Moby(bud);
                        DamageMoby(bud, budDamage, info, &moby->pos, &moby->row[2], 0);
                    }
                } else if (data->size == 0) {
                    VEC3 from;
                    VEC3 to;
                    VEC3 offset;
                    Moby *bud;

                    Set(&offset, RandRange(-0.25f, 0.25f), 0.0f, RandRange(-0.25f, 0.25f));
                    CopyPosition(&from, &moby->pos);
                    Add(&to, &from, &offset);
                    bud = ArenaAmoeboidSmall_Bud__FP4MobyPC4VEC3T1P8NavigateT0(moby, &from, &to, navigate, data->parent);
                    if (bud != 0) {
                        ArenaAmoeboidSmall_AddController__FP4Moby(bud);
                        Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(navigate, &bud->pos, 0, 4);
                        ArenaAmoeboidSmall_AddToGrid__FP4Moby(bud);
                        DamageMoby(bud, budDamage, info, &moby->pos, &moby->row[2], 0);
                    }
                }
            }
        }
    }
    return result;
}
