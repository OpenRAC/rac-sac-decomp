/* GCSFRAG_CreateTroupeFromForm__FP14GCSFRAG_TroupePC16LWMODEL_MaterialPC14GCSFRAG_ConfigPC8MobyForm -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a fragment troupe from a moby form: takes the form's local collision
 * sphere, or the geometry's bounding sphere when the form has none, and passes
 * the sphere's radius and the geometry to GCSFRAG_CreateTroupe.
 */

struct Sphere {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float r;                    /* 0x0C */
};

struct Vec3;
struct ApeGeomDef;
struct GCSFRAG_Troupe;
struct LWMODEL_Material;
struct GCSFRAG_Config;

struct MobyForm {
    char pad_00[0x04];
    struct ApeGeomDef *geom;    /* 0x04 */
};

extern int MOBY_GetLocalCollisionSphere__FP6SpherePC8MobyForm(struct Sphere *sphere, const struct MobyForm *form);
extern void LWMODEL_StaticGetBoundingSphere__FP6SpherePC10ApeGeomDef(struct Sphere *sphere, const struct ApeGeomDef *geom);
extern void GCSFRAG_CreateTroupe__FP14GCSFRAG_TroupePC16LWMODEL_MaterialPC14GCSFRAG_ConfigPC10ApeGeomDefiPC4VEC3ffT5(
    struct GCSFRAG_Troupe *troupe, struct LWMODEL_Material *material, struct GCSFRAG_Config *config,
    struct ApeGeomDef *geom, int a4, struct Vec3 *t0, float fa, float fb, struct Vec3 *t2);

void GCSFRAG_CreateTroupeFromForm__FP14GCSFRAG_TroupePC16LWMODEL_MaterialPC14GCSFRAG_ConfigPC8MobyForm(
    struct GCSFRAG_Troupe *troupe, struct LWMODEL_Material *material,
    struct GCSFRAG_Config *config, const struct MobyForm *form)
{
    struct Sphere sphere;
    struct ApeGeomDef *geom;

    geom = form->geom;
    if (MOBY_GetLocalCollisionSphere__FP6SpherePC8MobyForm(&sphere, form) == 0) {
        LWMODEL_StaticGetBoundingSphere__FP6SpherePC10ApeGeomDef(&sphere, geom);
    }
    GCSFRAG_CreateTroupe__FP14GCSFRAG_TroupePC16LWMODEL_MaterialPC14GCSFRAG_ConfigPC10ApeGeomDefiPC4VEC3ffT5(
        troupe, material, config, geom, 0, (struct Vec3 *)&sphere, sphere.r, 0.0f, (struct Vec3 *)&sphere);
}
