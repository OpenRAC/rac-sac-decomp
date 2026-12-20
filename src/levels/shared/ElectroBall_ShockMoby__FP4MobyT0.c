/* ElectroBall_ShockMoby__FP4MobyT0 -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a shock bolt on a free (or reclaimable) slot of the ball moby,
 * dispatches the hit through the target's handler and awards gadget
 * experience to the ball's owner.
 */

typedef struct Moby Moby;

typedef int (*HitFn)(float f, Moby *target, int a, int b, void *pos, void *dir, Moby *self);

typedef struct MobyType {
    char pad_00[0x20];
    HitFn hit;                      /* 0x20 */
} MobyType;

typedef struct ShockBolt {
    char pad_00[0x68];
    int kind;                       /* 0x68 */
} ShockBolt;

typedef struct DamageInfo {
    int mode;                       /* 0x00 */
    float value;                    /* 0x04 */
    int a;                          /* 0x08 */
    int b;                          /* 0x0C */
} DamageInfo;

typedef struct ShockVars {
    char pad_00[4];
    int slot[2];                    /* 0x04 */
    char pad_0C[0x14];
    int damageIndex;                /* 0x20 */
} ShockVars;

struct Moby {
    char pad_00[0x20];
    int field_20;                   /* 0x20 */
    char pad_24[0xC];
    int field_30;                   /* 0x30 */
    char pad_34[0xC];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    ShockVars *vars;                /* 0x58 */
};

extern DamageInfo g_weaponstats_damageInfo[];

extern int ShockBoltData_IsShocking__FP4Moby(Moby *moby);
extern ShockBolt *ShockBoltData_GetPointer__FUi(int slot);
extern void ShockBoltData_Free__FUi(int slot);
extern int ShockBoltData_ShockMoby__FPC4VEC3P4Moby(void *p, Moby *moby);
extern void *MOBY_GetOwner__FPC4Moby(Moby *moby);
extern void GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(void *player, int a, Moby *moby, int result);

static __inline__ int DispatchHit(Moby *target, int index, void *pos, void *dir, Moby *self)
{
    MobyType *type;
    DamageInfo *p;
    float f;

    type = target->type;
    if (type->hit == 0)
        return -1;
    p = &g_weaponstats_damageInfo[index];
    switch (p->mode) {
    case 0:
    case 1:
        f = p->value;
        break;
    case 2:
        f = p->value * 0.5f;
        break;
    default:
        f = p->value;
        break;
    }
    return type->hit(f, target, p->a, p->b, pos, dir, self);
}

void ElectroBall_ShockMoby__FP4MobyT0(Moby *self, Moby *target)
{
    ShockVars *vars;
    int found;
    int cand;
    int i;
    ShockBolt *bolt;
    int result;

    if (target == 0)
        return;
    if (target->type->hit == 0)
        return;
    vars = self->vars;
    if (ShockBoltData_IsShocking__FP4Moby(target) != 0)
        return;
    found = -1;
    cand = -1;
    for (i = 0; i < 2; i++) {
        bolt = ShockBoltData_GetPointer__FUi(vars->slot[i]);
        if (bolt == 0) {
            found = i;
            break;
        }
        if (bolt->kind == 2)
            cand = i;
    }
    if (found < 0) {
        if (cand >= 0) {
            ShockBoltData_Free__FUi(vars->slot[cand]);
            found = cand;
        }
        if (found < 0)
            return;
    }
    vars->slot[found] = ShockBoltData_ShockMoby__FPC4VEC3P4Moby(&self->field_30, target);
    result = DispatchHit(target, vars->damageIndex, &self->field_30, &self->field_20, self);
    GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(MOBY_GetOwner__FPC4Moby(self), 5, target, result);
}
