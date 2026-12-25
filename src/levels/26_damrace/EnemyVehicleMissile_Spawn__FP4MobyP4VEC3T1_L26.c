/* EnemyVehicleMissile_Spawn__FP4MobyP4VEC3T1 -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a missile for an enemy vehicle at a place, pointing in a direction, and returns
 * it, or 0 when there was no room for it.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

struct Moby;
struct MATRIX4;

typedef struct MissileVars {
    struct Moby *target;        /* 0x00 */
    struct Moby *owner;         /* 0x04 */
    float unk_08;               /* 0x08 */
    float dustCount;            /* 0x0C */
    float smokeCount;           /* 0x10 */
    unsigned char unk_14;       /* 0x14 */
    unsigned char unk_15;       /* 0x15 */
} MissileVars;

typedef struct Moby {
    VEC3 left; float leftW;     /* 0x00 */
    VEC3 up; float upW;         /* 0x10 */
    VEC3 at; float atW;         /* 0x20 */
    VEC3 pos; float posW;       /* 0x30 */
    char pad_40[0x18];
    MissileVars *vars;          /* 0x58 */
} Moby;

extern const VEC3 G_UpVector;
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const struct MATRIX4 *matrix, int n);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *up, const VEC3 *at, const VEC3 *look);
extern void VehicleSection_RegisterDynamicMoby__FP4Moby(Moby *moby);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

Moby *EnemyVehicleMissile_Spawn__FP4MobyP4VEC3T1(Moby *owner, const VEC3 *pos, const VEC3 *dir)
{
    Moby *missile = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x3AFB994F, 0x6DBC81BB, 0, 0);

    if (missile == 0) {
        return 0;
    } else {
        MissileVars *vars = missile->vars;

        vars->owner = owner;
        vars->unk_08 = 0.0f;
        vars->dustCount = 0.0f;
        vars->smokeCount = 0.0f;
        vars->unk_15 = 0;
        VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(&missile->left, &missile->up, dir, &G_UpVector);
        Copy(&missile->at, dir);
        Copy(&missile->pos, pos);
        missile->leftW = 0.0f;
        missile->upW = 0.0f;
        missile->atW = 0.0f;
        missile->posW = 1.0f;
        VehicleSection_RegisterDynamicMoby__FP4Moby(missile);
        return missile;
    }
}
