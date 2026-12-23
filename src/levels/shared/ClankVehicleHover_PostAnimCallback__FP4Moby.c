/* ClankVehicleHover_PostAnimCallback__FP4Moby -- 536 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the vehicle swings its left or right side out, damages every moby near
 * the tip of the bone on that side and pushes it sideways.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct AVec3 { float x, y, z, w; } AVec3;
typedef struct AMtx { AVec3 row[4]; } AMtx;

struct Moby;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(struct Moby *moby, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, struct Moby *source); /* 0x20 */
} MobyType;

typedef struct VehicleVars {
    char pad_00[0xF4];
    int anim;                   /* 0xF4 */
} VehicleVars;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44[0x14];
    VehicleVars *vars;          /* 0x58 */
} Moby;

extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *mtx, unsigned int bone, int flag, int t);
extern AVec3 *Mul__5AVec3RC4AMtx(AVec3 *self, const AMtx *matrix);
extern int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos, int *section, Moby **moby);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **found, int max, const VEC3 *pos, float radius, int form, int type, int ignore, int category);

static __inline__ void CopyQuad(AVec3 *self, const AVec3 *other)
{
    *(u128 *)self = *(const u128 *)other;
}

static __inline__ void SetVec(AVec3 *self, float x, float y, float z)
{
    self->x = x;
    self->y = y;
    self->z = z;
}

static __inline__ void SetRow(AVec3 *out, const VEC4 *v)
{
    float x = v->x;
    float y = v->y;
    float z = v->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ AVec3 *Row(AMtx *self, int i)
{
    return &self->row[i];
}

static __inline__ void LoadMatrix(AMtx *self, const MATRIX4 *m)
{
    AMtx rows;

    SetRow(Row(&rows, 0), &m->row[0]);
    SetRow(Row(&rows, 1), &m->row[1]);
    SetRow(Row(&rows, 2), &m->row[2]);
    SetRow(Row(&rows, 3), &m->row[3]);
    CopyQuad(&self->row[0], &rows.row[0]);
    CopyQuad(&self->row[1], &rows.row[1]);
    CopyQuad(&self->row[2], &rows.row[2]);
    CopyQuad(&self->row[3], &rows.row[3]);
}

static __inline__ float *Elements(VEC3 *v)
{
    return &v->x;
}

static __inline__ void CopyXYZ(float *out, const AVec3 *in)
{
    out[0] = in->x;
    out[1] = in->y;
    out[2] = in->z;
}

static __inline__ VEC3 ToVec3(const AVec3 *self)
{
    VEC3 v;

    CopyXYZ(Elements(&v), self);
    return v;
}

void ClankVehicleHover_PostAnimCallback__FP4Moby(Moby *moby)
{
    VehicleVars *vars = moby->vars;
    VEC4 push = { 1.0f, 0.0f, 0.0f, 0.0f };
    VEC3 pos;
    MATRIX4 world;
    AMtx mtx;
    int bone;

    if (vars->anim == 4) {
        bone = 0x12;
    } else if (vars->anim == 5) {
        bone = 0x13;
        push.x = -1.0f;
    } else {
        return;
    }
    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, &world, bone, 1, 0);
    LoadMatrix(&mtx, &world);
    {
        AVec3 end;
        VEC3 tip;
        Moby *found[32];
        int section;
        int count;
        int i;

        SetVec(&end, 0.0f, push.x * 10.0f, 0.0f);
        Mul__5AVec3RC4AMtx(&end, &mtx);
        tip = ToVec3(&end);
        pos = tip;
        VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(&tip, &pos, &section, 0);
        count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 32, &tip, 0.5f, 0x29, 1, 2, 1);
        for (i = 0; i < count; i++) {
            Moby *target = found[i];

            if (target->type->damage)
                target->type->damage(target, 0.0f, 2, 1, 0, &push, moby);
        }
    }
}
