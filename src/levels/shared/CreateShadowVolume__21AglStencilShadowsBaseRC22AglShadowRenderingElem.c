/* CreateShadowVolume__21AglStencilShadowsBaseRC22AglShadowRenderingElem -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds and draws the shadow volume of every mesh of a queued shadow caster, with the
 * light direction taken into the space of the caster.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];                    /* 0x00 */
} AMtx;

typedef struct AVec3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} __attribute__((aligned(16))) AVec3;

typedef struct AglShadowVolumeMesh {
    char pad_00[8];
    struct AglShadowVolumeMesh *next;   /* 0x08 */
} AglShadowVolumeMesh;

typedef struct AglShadowCaster {
    char pad_00[4];
    AglShadowVolumeMesh *meshes;    /* 0x04 */
    unsigned char isDisc;           /* 0x08 */
    float field_0C;                 /* 0x0C */
} AglShadowCaster;

typedef struct AglShadowRenderingElem {
    AMtx localToWorld;              /* 0x00 */
    AVec3 direction;                /* 0x40 */
    float length;                   /* 0x50 */
    AglShadowCaster *caster;        /* 0x54 */
    int field_58;                   /* 0x58 */
    unsigned char field_5C;         /* 0x5C */
    unsigned char field_5D;         /* 0x5D */
} AglShadowRenderingElem;

/* The virtual methods: the adjustment of the object, then the function. */
typedef struct ShadowsVtable {
    char pad_00[0x30];
    short createDelta;              /* 0x30 */
    short createIndex;
    void (*create)(void *self, AglShadowVolumeMesh *mesh, const AVec3 *direction, unsigned char flag,
                   float length);
    short renderDelta;              /* 0x38 */
    short renderIndex;
    void (*render)(void *self, AglShadowVolumeMesh *mesh, const AglShadowRenderingElem *elem,
                   void *vertex);
} ShadowsVtable;

typedef struct AglStencilShadowsBase {
    void *vertex;                   /* 0x00 */
    char pad_04[0x38];
    float field_3C;                 /* 0x3C */
    char pad_40[8];
    const ShadowsVtable *vtable;          /* 0x48 */
} AglStencilShadowsBase;

extern AVec3 *InvMul33__5AVec3RC5AVec3RC4AMtx(AVec3 *out, const AVec3 *v, const AMtx *m);
extern void CreateDiscShadowVolume__21AglStencilShadowsBaseP19AglShadowVolumeMeshRC5AVec3f(
    AglStencilShadowsBase *self, AglShadowVolumeMesh *mesh, const AVec3 *direction, float length);
extern void SkinSubMeshes__15AglShadowCasterRC22AglShadowRenderingElem(
    AglShadowCaster *self, const AglShadowRenderingElem *elem);

void CreateShadowVolume__21AglStencilShadowsBaseRC22AglShadowRenderingElem(
    AglStencilShadowsBase *self, const AglShadowRenderingElem *elem)
{
    if (elem->caster != 0) {
        AVec3 direction;
        AglShadowVolumeMesh *mesh;

        self->field_3C = elem->caster->field_0C;
        InvMul33__5AVec3RC5AVec3RC4AMtx(&direction, &elem->direction, &elem->localToWorld);
        for (mesh = elem->caster->meshes; mesh != 0; mesh = mesh->next) {
            if (elem->caster->isDisc) {
                CreateDiscShadowVolume__21AglStencilShadowsBaseP19AglShadowVolumeMeshRC5AVec3f(
                    self, mesh, &direction, elem->length);
            } else {
                SkinSubMeshes__15AglShadowCasterRC22AglShadowRenderingElem(elem->caster, elem);
                self->vtable->create((char *)self + self->vtable->createDelta, mesh, &direction,
                                     elem->field_5D, elem->length);
            }
            self->vtable->render((char *)self + self->vtable->renderDelta, mesh, elem, self->vertex);
        }
    }
}
