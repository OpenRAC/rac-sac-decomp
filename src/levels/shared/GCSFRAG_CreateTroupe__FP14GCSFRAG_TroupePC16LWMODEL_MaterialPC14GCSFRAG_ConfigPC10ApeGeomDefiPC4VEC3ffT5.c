/* GCSFRAG_CreateTroupe__FP14GCSFRAG_TroupePC16LWMODEL_MaterialPC14GCSFRAG_ConfigPC10ApeGeomDefiPC4VEC3ffT5 -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a troupe of flying fragments: its configuration, its model (whole or
 * only the chosen mesh groups), the pivot, the size and the direction of flight.
 * A direction too short to normalise is replaced by a random one.
 * The retail code also copies the one-byte material of the troupe to a local that
 * is never read.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct ACTOR_Type ACTOR_Type;
typedef struct ApeGeomDef ApeGeomDef;
typedef struct GCSFRAG_Config GCSFRAG_Config;

typedef struct LWMODEL_File { int words[5]; } LWMODEL_File;
typedef struct Empty {
} Empty;

/* A class without data of its own on this platform: one byte, nothing in it. */
typedef struct LWMODEL_Material {
    Empty base;
    unsigned char unk_00;                   /* 0x00 */
} LWMODEL_Material;

typedef struct GCSFRAG_Troupe {
    char pad_00[0x1C];
    LWMODEL_File file;                      /* 0x1C */
    LWMODEL_Material material;              /* 0x30 */
    char pad_31[0xB];
    VEC3 pivot;                             /* 0x3C */
    float radius;                           /* 0x48 */
    VEC3 velocity;                          /* 0x4C */
    VEC3 direction;                         /* 0x58 */
} GCSFRAG_Troupe;

extern const ACTOR_Type D_L24_0025C700;
extern float sqrtf(float x);
extern int rand(void);
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(GCSFRAG_Troupe *troupe, const ACTOR_Type *type);
extern void GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(GCSFRAG_Troupe *troupe, const GCSFRAG_Config *config);
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(LWMODEL_File *file, const ApeGeomDef *geom);
extern void LWMODEL_FileCreateFromMeshGroups__FP12LWMODEL_FilePC10ApeGeomDefiPC4VEC3f(LWMODEL_File *file, const ApeGeomDef *geom, int groups, const VEC3 *pivot, float scale);
extern void MU_RandSeedDirectionVec3__FP4VEC3ff(VEC3 *out, float a, float b);

/* Empty on this platform: the material is handed over by value and not used. */
static __inline__ void InitMaterial(LWMODEL_Material material)
{
}

/* Returns 0 when the vector is too short to have a direction. */
static __inline__ unsigned char Normalize(VEC3 *out, const VEC3 *in)
{
    float lengthSq = in->x * in->x + in->y * in->y + in->z * in->z;
    float scale;

    if (lengthSq < 9.53674316e-07f)
        return 0;
    scale = 1.0f / sqrtf(lengthSq);
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
    return 1;
}

void GCSFRAG_CreateTroupe__FP14GCSFRAG_TroupePC16LWMODEL_MaterialPC14GCSFRAG_ConfigPC10ApeGeomDefiPC4VEC3ffT5(GCSFRAG_Troupe *self, const LWMODEL_Material *material, const GCSFRAG_Config *config, const ApeGeomDef *geom, int groups, const VEC3 *pivot, float radius, float scale, const VEC3 *velocity)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(self, &D_L24_0025C700);
    InitMaterial(self->material);
    GCSFRAG_RefreshTroupe__FP14GCSFRAG_TroupePC14GCSFRAG_Config(self, config);
    if (groups != 0)
        LWMODEL_FileCreateFromMeshGroups__FP12LWMODEL_FilePC10ApeGeomDefiPC4VEC3f(&self->file, geom, groups, pivot, scale);
    else
        LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(&self->file, geom);
    self->pivot = *pivot;
    self->radius = radius;
    self->velocity = *velocity;
    if (!Normalize(&self->direction, &self->velocity))
        MU_RandSeedDirectionVec3__FP4VEC3ff(&self->direction, (float)rand(), (float)rand());
}
