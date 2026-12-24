/* Arena1CameraStand_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the camera stand: emits smoke and shrapnel, passes the damage on to the
 * breakable tie, spews bolts and destroys the stand.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

struct Moby;

typedef int (*DamageFunc)(struct Moby *self, float damage, int type, int strength,
    const VEC4 *point, const VEC4 *direction, struct Moby *source);

typedef struct MobyType {
    char pad_00[0x20];
    DamageFunc damage;              /* 0x20 */
} MobyType;

typedef struct StandParams {
    void *tie;                      /* 0x00 */
} StandParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    StandParams *params;            /* 0x54 */
} Moby;

typedef struct LWMODEL_File {
    char pad_00[0x34];
} LWMODEL_File;

typedef struct LWSHRAPNEL_Group {
    char pad_00[0x20];
    LWMODEL_File *models;           /* 0x20 */
    char pad_24[4];
    int count;                      /* 0x28 */
} LWSHRAPNEL_Group;

extern LWSHRAPNEL_Group D_L03_003DC708;

extern int rand(void);
extern void BREAKABLE_EmitSmokeCenter__FPC4VEC3f(const VEC3 *pos, float size);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *pos, float size);
extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(LWSHRAPNEL_Group *group,
    const Moby *moby, const VEC3 **positions);
extern const VEC4 *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const LWMODEL_File *file,
    const void *geom);
extern Moby *TIE_GetBreakable__FP3Tie(void *tie);
extern void BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int count);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

/* Emits the shrapnel and a puff of smoke, sized by its model, at every piece. */
static __inline__ void EmitShrapnel(const Moby *moby)
{
    const VEC3 *positions[16];
    int i;

    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(&D_L03_003DC708, moby, positions);
    for (i = 0; i < D_L03_003DC708.count; i++) {
        const VEC3 *pos = positions[i];

        if (pos != 0) {
            BREAKABLE_EmitSmokePiece__FPC4VEC3f(pos,
                LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(&D_L03_003DC708.models[i], 0)->w);
        }
    }
}

int Arena1CameraStand_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage,
    int type, int strength, const VEC4 *point, const VEC4 *direction, Moby *source)
{
    StandParams *params = self->params;
    Moby *breakable;

    BREAKABLE_EmitSmokeCenter__FPC4VEC3f((const VEC3 *)&self->matrix.row[3], 0.5f);
    EmitShrapnel(self);
    breakable = TIE_GetBreakable__FP3Tie(params->tie);
    if (breakable != 0) {
        breakable->type->damage(breakable, damage, type, strength, point, direction, source);
    }
    BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(&self->matrix, rand() % 3 + 0x3A);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    return 3;
}
