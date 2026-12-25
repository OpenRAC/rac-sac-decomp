/* OperaController_DamageBreakables__FP4Mobyf -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * In verse 4, looks for a moby just ahead of the given one and damages
 * it when its type can take damage.
 * The height of the search point is written twice, first computed and then raised.
 * The result of the damage call is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MobyType {
    char pad_00[0x20];
    void *damage;                   /* 0x20 */
} MobyType;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    float unk_2C;                   /* 0x2C */
    VEC3 pos;                       /* 0x30 */
    float unk_3C;                   /* 0x3C */
    MobyType *type;                 /* 0x40 */
} Moby;

extern int D_L18_00214204;
extern Moby *MOBYCOLL_FindMobyWithDownRay__FPC4VEC3fiii25MobyFormCollisionCategory(const VEC3 *pos, float length, int attributes, int a, int b, int category);
extern int MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(Moby *moby, float amount, int type, int strength, const VEC3 *pos, const VEC3 *dir, Moby *source);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void OperaController_DamageBreakables__FP4Mobyf(Moby *self, float distance)
{
    if (D_L18_00214204 == 4) {
        VEC3 pos;
        Moby *moby;

        AddScaled(&pos, &self->pos, &self->forward, distance);
        pos.y += distance;
        moby = MOBYCOLL_FindMobyWithDownRay__FPC4VEC3fiii25MobyFormCollisionCategory(&pos, distance, 0x1021, 1, 0x20, 1);
        if (moby != 0 && moby->type->damage != 0) {
            MOBY_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC3T4T0(moby, 100.0f, 2, 1, &self->pos, &self->forward, self);
        }
    }
}
