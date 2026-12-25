/* MaceGladiator_ShockwaveCallback__FP4MobyPC4VEC3f -- 468 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs while the gladiator's shock wave spreads: breaks what the ring reaches and hurts
 * the player when he stands on its edge without having jumped over it.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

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

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int modelHash;         /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
} Moby;

extern int G_levelId;

extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC3 *pos, float radius, unsigned int flags);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int index, VEC3 *pos);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern void ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(
    unsigned int index, float damage, int type, int strength, VEC4 *pos, VEC4 *dir, Moby *source);

static __inline__ unsigned int GetModelHash(const Moby *moby)
{
    return moby->type->forms[moby->form].modelHash;
}

static __inline__ void SetPoint(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

/* Difference of two points on the ground plane. */
static __inline__ void FlatDelta(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

/* Hits the player with the strength of one of the gladiator's attacks. */
static __inline__ void AttackTarget(Moby *moby, unsigned int attack, VEC4 *pos)
{
    float damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(GetModelHash(moby), attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    int type = ENEMYSTATS_GetAttackType__FUiUiUib(GetModelHash(moby), attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    int strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(GetModelHash(moby), attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

    ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(0, damage, type, strength, pos, &moby->forward, moby);
}

void MaceGladiator_ShockwaveCallback__FP4MobyPC4VEC3f(Moby *moby, const VEC3 *pos, float radius)
{
    VEC3 target;
    VEC2 delta;
    float distance;

    GU_DamageBreakables__FPC4VEC3fUi(pos, radius, 0);
    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    FlatDelta(&delta, pos, &target);
    distance = delta.x * delta.x + delta.y * delta.y;
    if (distance >= radius * radius - 0.5f && distance <= radius * radius && target.y <= pos->y + 0.7f) {
        VEC4 point;

        SetPoint(&point, pos);
        AttackTarget(moby, 0x1ABC6E71, &point);
    }
}
