/* FireSnake_Collision__FP4Moby -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets every burnable moby touching the body of the fire snake on fire, with the
 * damage of the plasma whip's current level.
 */

#define MAX_TARGETS 20

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Sphere {
    VEC3 center;            /* 0x00 */
    float radius;           /* 0x0C */
} Sphere;

typedef struct MobyForm {
    char pad_00[0x60];
    void *collision;        /* 0x60 */
} MobyForm;

typedef struct MobyType {
    char pad_00[0x10];
    MobyForm *form;         /* 0x10 */
} MobyType;

typedef struct FireSnakeState {
    int unk_00;             /* 0x00 */
    VEC3 points[10];        /* 0x04 */
} FireSnakeState;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;         /* 0x40 */
    char pad_44[0x58 - 0x44];
    FireSnakeState *state;  /* 0x58 */
} Moby;

typedef struct GadgetData {
    char pad_00[0x5C];
    int level;              /* 0x5C */
} GadgetData;

typedef struct DamageInfo {
    int unk_00;             /* 0x00 */
    float damage;           /* 0x04 */
    int unk_08;             /* 0x08 */
    int strength;           /* 0x0C */
} DamageInfo;

struct PLAYER;
struct MobyFlameEffect;
typedef struct MobyFlameConfig {
    int unk_00;             /* 0x00 */
    float unk_04;           /* 0x04 */
    int unk_08;             /* 0x08 */
} MobyFlameConfig;

extern DamageInfo g_weaponstats_damageInfo[];
extern const MobyFlameConfig D_L03_002D6FD8;

extern int MOBYCOLL_FindMobysWithSphereArray__FPP4MobyiPC6Sphereiiii25MobyFormCollisionCategory(Moby **mobys, int max, const Sphere *spheres, int count, int formFlags, int typeFlags, int ignoreFlags, int category);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern struct PLAYER *MOBY_GetOwner__FPC4Moby(const Moby *moby);
extern const struct MobyFlameEffect *PlasmaWhipShared_GetMobyFlameEffect__Fv(void);
extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(Moby *moby, const MobyFlameConfig *config, float damage, unsigned int flags, struct PLAYER *player, int strength, int refresh, const struct MobyFlameEffect *effect, const VEC3 *pos);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void FireSnake_Collision__FP4Moby(Moby *self)
{
    FireSnakeState *state = self->state;
    Sphere spheres[10];
    Moby *targets[MAX_TARGETS];
    int level;
    int count;
    int i;
    int n;

    for (i = 0, n = 0; i < 10; i += 2, n++) {
        CopyVec3(&spheres[n].center, &state->points[i]);
        spheres[n].radius = 0.3f;
    }

    count = MOBYCOLL_FindMobysWithSphereArray__FPP4MobyiPC6Sphereiiii25MobyFormCollisionCategory(targets, MAX_TARGETS, spheres, 5, 0x69, 1, 0xAE3E, 1);
    level = GADGET_GetData__FUi(7)->level + 0xA1;
    for (n = 0; n < count; n++) {
        Moby *target = targets[n];
        const DamageInfo *info = &g_weaponstats_damageInfo[level];

        if (target->type != 0 && target->type->form->collision != 0) {
            struct PLAYER *owner = MOBY_GetOwner__FPC4Moby(self);

            MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(target, &D_L03_002D6FD8, info->damage, 7, owner, info->strength, 1, PlasmaWhipShared_GetMobyFlameEffect__Fv(), 0);
        }
    }
}
