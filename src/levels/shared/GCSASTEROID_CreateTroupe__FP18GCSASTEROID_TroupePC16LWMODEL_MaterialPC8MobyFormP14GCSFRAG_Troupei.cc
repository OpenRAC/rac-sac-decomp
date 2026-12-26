/* GCSASTEROID_CreateTroupe__FP18GCSASTEROID_TroupePC16LWMODEL_MaterialPC8MobyFormP14GCSFRAG_Troupei -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a troupe of asteroids of one form: opens its model, takes the collision
 * radius of the form, or the reach of the bounding sphere of the model when the
 * form has none, and keeps the fragments used when an asteroid breaks.
 *
 * The class of the material has no data on this platform. Its assignment moves nothing that
 * counts: the retail code copies the one byte it takes up to the stack and never reads it.
 */

struct VEC3 { float x, y, z; };
struct ApeGeomDef { char data[4]; };

struct MobyForm {
    int field_00;
    const ApeGeomDef *geom;         /* 0x04 */
    char pad_08[0xC];
    void *field_14;                 /* 0x14 */
    char pad_18[8];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
};

extern "C" {
float sqrtf(float x);
}
static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Vec3Length(const VEC3 *v)
{
    return Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

struct Sphere { VEC3 center; float radius; };
struct LWMODEL_File { char data[0x14]; };

struct LWMODEL_Material {
};

struct GCSASTEROID_Troupe {
    char pad_00[0x1C];
    unsigned int formId;            /* 0x1C */
    LWMODEL_File model;             /* 0x20 */
    LWMODEL_Material material;      /* 0x34 */
    float radius;                   /* 0x38 */
    void *field_3C;                 /* 0x3C */
    void *fragments;                /* 0x40 */
    int fragmentCount;              /* 0x44 */
};

extern "C" {
extern const char D_L24_0025AC30[];
void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(LWMODEL_File *file, const ApeGeomDef *geom);
float MOBY_GetLocalCollisionRadius__FPC8MobyForm(const MobyForm *form);
Sphere *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const LWMODEL_File *file, const ApeGeomDef *geom);
}

extern "C" void GCSASTEROID_CreateTroupe__FP18GCSASTEROID_TroupePC16LWMODEL_MaterialPC8MobyFormP14GCSFRAG_Troupei(
    GCSASTEROID_Troupe *troupe, const LWMODEL_Material *material, const MobyForm *form, void *fragments,
    int fragmentCount)
{
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(troupe, D_L24_0025AC30);
    troupe->material = *material;
    LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(&troupe->model, form->geom);
    troupe->radius = MOBY_GetLocalCollisionRadius__FPC8MobyForm(form);
    if (troupe->radius <= 0.0f) {
        const Sphere *sphere = LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(&troupe->model, 0);
        float reach = Vec3Length(&sphere->center);

        troupe->radius = sphere->radius + reach;
    }
    troupe->field_3C = form->field_14;
    troupe->fragments = fragments;
    troupe->fragmentCount = fragmentCount;
    troupe->formId = form->id;
}
