/* Ryno_RynoceratorVaporize__FP4Moby -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hits every active enemy within 15 metres with the vaporize damage, credits
 * the experience to the owner of the weapon and plays an effect on each.
 * The hit handler is tested a second time before it is called, and damage modes 0
 * and 1 are tested although they give the same value as the default; the retail
 * code performs these tests too.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct Moby Moby;

typedef int (*HitFn)(float amount, Moby *target, int a, int b, void *pos, void *dir, Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                      /* 0x20 */
} MobyType;

typedef struct DamageInfo {
    int mode;                       /* 0x00 */
    float value;                    /* 0x04 */
    int a;                          /* 0x08 */
    int b;                          /* 0x0C */
} DamageInfo;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x20];
    unsigned int flags;             /* 0x64 */
};

extern DamageInfo g_weaponstats_damageInfo[];

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern void MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(const Moby *moby, VEC3 *out, int predict, int useBone);
extern void *MOBY_GetOwner__FPC4Moby(const Moby *moby);
extern void GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(void *player, unsigned int gadget, Moby *moby, int result);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);

static __inline__ int DispatchHit(Moby *target, int index, void *pos, void *dir, Moby *source)
{
    MobyType *type;
    DamageInfo *info;
    float amount;

    type = target->type;
    if (type->hit == 0)
        return -1;
    info = &g_weaponstats_damageInfo[index];
    switch (info->mode) {
    case 2:
        amount = info->value * 0.5f;
        break;
    case 0:
    case 1:
    default:
        amount = info->value;
        break;
    }
    return type->hit(amount, target, info->a, info->b, pos, dir, source);
}

void Ryno_RynoceratorVaporize__FP4Moby(Moby *self)
{
    Moby *found[16];
    int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 16, &self->pos, 15.0f, 0x129, 0x101, 2, 1);
    int i;

    for (i = 0; i < count; i++) {
        Moby *target = found[i];

        if (target->type->hit != 0 && (target->flags & 0x200)) {
            VEC3 pos;
            int result;

            MOBY_GetMobyTargetPos__FPC4MobyP4VEC3bT2(target, &pos, 0, 0);
            result = DispatchHit(target, 182, 0, 0, self);
            GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(MOBY_GetOwner__FPC4Moby(self), 10, target, result);
            FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x21, &pos);
        }
    }
}
