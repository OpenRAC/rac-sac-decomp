/* Update__10Piggy_Bitef -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hurts the target once, two thirds into the bite animation.
 */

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

typedef struct PiggyData {
    char pad_00[0x64];
    int unk_64;                     /* 0x64 */
    Moby *target;                   /* 0x68 */
    int size;                       /* 0x6C */
    unsigned char scripted;         /* 0x70 */
} PiggyData;

struct Moby {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    PiggyData *data;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

typedef struct PiggyBiteData {
    unsigned char hasBitten;        /* 0x00 */
} PiggyBiteData;

typedef struct StateMachine {
    char pad_00[0xC];
    PiggyBiteData *data;    /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Piggy_Bite {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} Piggy_Bite;

extern DamageInfo g_weaponstats_damageInfo[];

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);

static __inline__ void CheckTarget(PiggyData *data)
{
    if (data->target != 0 && (data->target->flags & 0xF) != 1) {
        data->target = 0;
    }
}

static __inline__ int DamageMoby(Moby *target, int index, const VEC4 *position, const VEC4 *direction, Moby *source)
{
    MobyType *type = target->type;
    const DamageInfo *info;
    float damage;

    if (type->damage == 0) {
        return -1;
    }
    info = &g_weaponstats_damageInfo[index];
    switch (info->mode) {
    case 2:
        damage = info->damage * 0.5f;
        break;
    case 0:
    case 1:
    default:
        damage = info->damage;
        break;
    }
    return type->damage(target, damage, info->type, info->strength, position, direction, source);
}

void Update__10Piggy_Bitef(Piggy_Bite *self, float dt)
{
    Moby *moby = self->machine->moby;
    PiggyData *data = moby->data;
    PiggyBiteData *bite;

    CheckTarget(data);
    bite = self->machine->data;
    if (!bite->hasBitten) {
        if (MOBY_GetMobyAnimTime__FPC4Moby(moby) > 2.0f / 3.0f) {
            bite->hasBitten = 1;
            if (data->target != 0) {
                DamageMoby(data->target, data->size + 0x81, &moby->pos, 0, moby);
            }
        }
    }
}
