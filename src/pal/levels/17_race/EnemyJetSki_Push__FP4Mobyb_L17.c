/* EnemyJetSki_Push__FP4Mobyb -- 336 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Pushes the enemy jet ski to one side; its rider stops firing.
 * Both branches of the test of the rider's animation make the same call, as in
 * the original code.
 * Adapted from rac-sac-decomp src/levels/17_race/EnemySpeedBoat_Push__FP4Mobyb_L17.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;
struct Moby;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MobyFuncs {
    char pad00[0x10];
    int (*damage)(struct Moby *m, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, struct Moby *source);
} MobyFuncs;

typedef struct MobyModel { char pad00[0x20]; unsigned id; char pad24[0x10]; } MobyModel;
typedef struct MobyType { int pad00; const MobyModel *models; int pad08[2]; const MobyFuncs *funcs; char pad14[0x1C]; unsigned id; } MobyType;

typedef struct Moby {
    MATRIX4 mat;
    const MobyType *type;
    unsigned char index, state, fireState, pad47;
    struct AnimSet *animSet;
    char pad4C[8];
    void *data;
    void *vars;
    char pad5C[8];
    unsigned flags;
    char pad68[8];
    float timer;
} Moby;

extern int PAR_IsGroupDestroyed__FPC9PAR_Group(const void *g);
extern void PAR_DestroyGroup__FP9PAR_Group(void *g);
typedef struct ANIM_Manipulator { char pad00[0x14]; QUAT turn; char pad24[0x10]; } ANIM_Manipulator;

typedef struct ANIM_Secondary { char *instance; int pad04[2]; float weight; } ANIM_Secondary;

typedef struct AnimSet {
    char pad00[0x88];
    char instance[0x44];    /* 0x88 */
    char **animations;      /* 0xCC */
} AnimSet;

/* State of the enemy jet ski. */
typedef struct VehicleEnemy {
    char pad00[0x30];
    float friction;         /* 0x30 */
    char pad34[0x60];
    float pushPos, pushVel; /* 0x94 */
    char pad9C[8];
    int riderAnim;          /* 0xA4 */
    ANIM_Secondary rider;   /* 0xA8 */
    char padB8[8];
    ANIM_Manipulator body;  /* 0xC0 */
    ANIM_Manipulator gunner; /* 0xF4 */
    QUAT torso;             /* 0x128 */
    char pad138[0x2C];
    char charge[0x28];      /* 0x164 */
} VehicleEnemy;

extern void ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(void *animation, void *instance);
extern void ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(Moby *m, ANIM_Secondary *s, unsigned anim, float a, float b);
extern const QUAT D_L17_0032CDA0;

static __inline__ VehicleEnemy *Vars(Moby *moby) { return (VehicleEnemy *)moby->vars; }

/* Starts an animation of the rider on top of the one of the jet ski. */
static __inline__ void SetRiderAnim(Moby *moby, int anim, float weight)
{
    VehicleEnemy *v = Vars(moby);

    ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(*moby->animSet->animations + 0x80, moby->animSet->instance);
    if (v->riderAnim == 8) {
        ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(moby, &v->rider, anim, 0.0f, 0.0f);
    } else {
        ANIM_SecondarySnapTo__FP4MobyP14ANIM_SecondaryUiff(moby, &v->rider, anim, 0.0f, 0.0f);
    }
    v->riderAnim = anim;
    v->rider.weight = weight;
}

static __inline__ void StopFire(Moby *moby)
{
    VehicleEnemy *v = Vars(moby);

    if (v->riderAnim == 1)
        SetRiderAnim(moby, 2, 1.0f);
    moby->fireState = 5;
    if (!PAR_IsGroupDestroyed__FPC9PAR_Group(v->charge))
        PAR_DestroyGroup__FP9PAR_Group(v->charge);
    v->torso = D_L17_0032CDA0;
}

void EnemyJetSki_Push__FP4Mobyb(Moby *moby, int right)
{
    if (moby->state != 1 && !(moby->flags & 8)) {
        VehicleEnemy *v = moby->vars;

        moby->state = 1;
        v->pushPos = right ? 15.0f * (1.0f / 25.0f) : -15.0f * (1.0f / 25.0f);
        v->pushVel = 0.0f;
        v->friction = 0.0f;
        StopFire(moby);
    }
}
