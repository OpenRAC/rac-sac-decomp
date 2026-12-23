/* Lvl08Barricade_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the outer layer of the barricade when it is hit by the one kind of moby
 * that can damage it: removes it from the grid, emits shrapnel and smoke and
 * plays the breaking sound.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Moby Moby;

typedef struct {
    char pad_00[0x34];
} LWMODEL_File;

typedef struct {
    char pad_00[0x20];
    LWMODEL_File *models;            /* 0x20 */
    char pad_24[4];
    int count;                       /* 0x28 */
    char pad_2C[0xC];
} LWSHRAPNEL_Group;

typedef struct {
    unsigned short index;            /* 0x00 */
    unsigned char kind;              /* 0x02 */
    unsigned char grid;              /* 0x03 */
    Moby *owner;                     /* 0x04 */
} WorldGridIntersectResult;

typedef struct {
    char pad_00[0x30];
    unsigned int id;                 /* 0x30 */
} MobyType;

typedef struct {
    char pad_00[0x68];
} WorldGrid;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                        /* 0x30 */
    char pad_3C[4];
    MobyType *type;                  /* 0x40 */
    char pad_44[0x14];
    WorldGridIntersectResult *state; /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;        /* 0x74 */
};

extern WorldGrid G_dynaGrid[];
extern LWSHRAPNEL_Group D_L23_00340CA8;
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(
    LWSHRAPNEL_Group *group, const Moby *moby, const VEC3 **positions);
extern const VEC4 *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
    const LWMODEL_File *model, const void *geom);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *pos, float radius);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(
    unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);

static __inline__ void RemoveFromGrid(WorldGrid *grid, WorldGridIntersectResult *link)
{
    if (link->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, link->index);
        link->index = 0xFFFF;
    }
}

int Lvl08Barricade_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *point, const VEC4 *direction, Moby *attacker)
{
    WorldGridIntersectResult *link = self->state;
    const VEC3 *positions[16];
    int i;

    if (attacker == 0 || attacker->type->id != 0x972BED7D) {
        return 0;
    }
    RemoveFromGrid(&G_dynaGrid[link->grid], link);
    self->drawFlags = 0xFFFD;
    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(&D_L23_00340CA8, self, positions);
    for (i = 0; i < D_L23_00340CA8.count; i++) {
        const VEC3 *pos = positions[i];

        if (pos != 0) {
            BREAKABLE_EmitSmokePiece__FPC4VEC3f(
                pos, LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(&D_L23_00340CA8.models[i], 0)->w);
        }
    }
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xDE725A7A, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    return 0;
}
