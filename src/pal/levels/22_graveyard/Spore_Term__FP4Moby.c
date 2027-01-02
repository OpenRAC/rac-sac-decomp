/* Spore_Term__FP4Moby -- 804 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Bursts the spore: damages every moby around it, emits its firecrackers, awards
 * the skill point when its conditions hold, then releases its effects and its world
 * grid entry.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x20];
    void (*hit)(Moby *moby, float damage, int type, int strength, const VEC3 *pos, const VEC3 *dir, Moby *source); /* 0x20 */
    char pad_24[0x28];
    unsigned short unk_4C;          /* 0x4C */
} MobyType;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    struct SporeState *state;       /* 0x58 */
};

typedef struct VMethod {
    short delta;
    short index;
    int (*func)();
} VMethod;

typedef struct Effect {
    struct Effect *next;            /* 0x00 */
    struct Effect *prev;            /* 0x04 */
    const VMethod *vtbl;            /* 0x08 */
} Effect;

typedef struct EffectList {
    Effect *head;                   /* 0x00 */
} EffectList;

typedef struct GridLink {
    struct GridLink *next;          /* 0x00 */
    char pad_04[0x10];
    struct GridLink **prev;         /* 0x14 */
} GridLink;

typedef struct SporeState {
    char pad_00[8];
    GridLink link;                  /* 0x08 */
    char pad_20[0x10];
    EffectList effects;             /* 0x30 */
} SporeState;

typedef struct SkillPointTempData {
    char pad_00[0xC];
    unsigned char field_0C;         /* 0x0C */
} SkillPointTempData;

extern unsigned int G_levelId;
extern SkillPointTempData g_skillPointTempData;

extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern float sqrtf(float x);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (lengthSq < 9.5367432e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(lengthSq);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void UnlinkNode(GridLink *link)
{
    if (link->prev != 0) {
        *link->prev = link->next;
        if (link->next != 0) {
            link->next->prev = link->prev;
        }
        link->prev = 0;
    }
}

/* Two methods of an effect: ending it on the enemy tells whether it was still
 * running, removing it from the list returns nothing. */
typedef int (*EffectEndMethod)();

typedef void (*EffectRemoveMethod)();

static __inline__ void DestroyEffects(EffectList *list, Moby *moby)
{
    while (list->head != 0) {
        Effect *effect = list->head;

        ((EffectEndMethod)effect->vtbl[4].func)((char *)effect + effect->vtbl[4].delta, moby);
        ((EffectRemoveMethod)effect->vtbl[2].func)((char *)effect + effect->vtbl[2].delta, moby);
    }
}

void Spore_Term__FP4Moby(Moby *self)
{
    SporeState *state = self->state;
    Moby *found[12];
    int count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 12, &self->pos, 2.0f, 0x29, 1, 0xAE3E, 1);
    int i;

    for (i = 0; i < count; i++) {
        if (found[i] != self && found[i]->type->hit != 0) {
            VEC3 dir;
            MobyType *type;
            float damage;
            int kind;
            int strength;

            Sub(&dir, &found[i]->pos, &self->pos);
            Normalize(&dir);
            type = found[i]->type;
            damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(0x87610D90, 0xECBC670A, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
            kind = ENEMYSTATS_GetAttackType__FUiUiUib(0x87610D90, 0xECBC670A, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
            strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(0x87610D90, 0xECBC670A, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
            type->hit(found[i], damage, kind, strength, &self->pos, &dir, self);
        }
    }
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(5, &self->pos);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(8, &self->pos);
    if (G_levelId == 22) {
        if (g_skillPointTempData.field_0C > 0 && g_skillPointTempData.field_0C < 0x40 && self->type->unk_4C == 1) {
            HUD_oneLiner__FPCcUi(0, 0x765);
            GLOBAL_SetFlagBit__FUiUcUc(0x1D, 0xFF, 5);
            g_skillPointTempData.field_0C = 0x40;
        }
    }
    DestroyEffects(&state->effects, self);
    UnlinkNode(&state->link);
    LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
}
