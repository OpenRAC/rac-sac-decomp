/* SkinSubMeshes__15AglShadowCasterRC22AglShadowRenderingElem -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the caster's mesh list and skins each mesh whose virtual slot at
 * 0x34 is populated.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0F0328.c (list walk shape).
 */

struct AglShadowMeshBase;
struct AglShadowRenderingElem;

struct AglShadowMeshVtbl {
    void *slot00[13];           /* 0x00 */
    void *slot34;               /* 0x34 */
};

struct AglShadowMeshBase {
    const struct AglShadowMeshVtbl *vtbl;   /* 0x00 */
};

struct AglShadowMeshNode {
    struct AglShadowMeshBase *mesh; /* 0x00 */
    unsigned char pad04[4];
    struct AglShadowMeshNode *next; /* 0x08 */
};

struct AglShadowCaster {
    unsigned char pad00[4];
    struct AglShadowMeshNode *list; /* 0x04 */
};

extern void Skin__17AglShadowMeshBaseRC22AglShadowRenderingElem(struct AglShadowMeshBase *mesh, const struct AglShadowRenderingElem *elem);

void SkinSubMeshes__15AglShadowCasterRC22AglShadowRenderingElem(struct AglShadowCaster *self, const struct AglShadowRenderingElem *elem)
{
    struct AglShadowMeshNode *node;

    for (node = self->list; node != 0; node = node->next) {
        if (node->mesh->vtbl->slot34 != 0) {
            Skin__17AglShadowMeshBaseRC22AglShadowRenderingElem(node->mesh, elem);
        }
    }
}
