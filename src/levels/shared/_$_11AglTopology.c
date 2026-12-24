/* _$_11AglTopology -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys a topology: releases the submeshes and materials of its slots, frees
 * its shadow caster, then runs the slot and base destructors.
 *
 * The retail code itself tests the address of the slot array for null, which it never is.
 */

struct AglSubMesh;
struct AglMaterial;

typedef struct AglTopologySlot {
    struct AglSubMesh *mesh;        /* 0x00 */
    struct AglMaterial *material;   /* 0x04 */
} AglTopologySlot;

typedef struct AglTopology {
    char pad_00[0xC];
    const void *vtable;             /* 0x0C */
    AglTopologySlot slots[32];      /* 0x10 */
    unsigned short slotCount;       /* 0x110 */
    unsigned char hasShadowCaster : 1;  /* 0x112 */
    char pad_113[0x25];
    void *shadowCaster;             /* 0x138 */
} __attribute__((aligned(16))) AglTopology;

extern const char _vt$11AglTopology[];
extern void *__as__t10ApeTRefPtr1Z10AglSubMeshP10AglSubMesh(void *reference, struct AglSubMesh *value);
extern void *__as__t10ApeTRefPtr1Z11AglMaterialP11AglMaterial(void *reference, struct AglMaterial *value);
extern void DestroyShadowCaster__23AglStencilShadowMgrBaseP15AglShadowCaster(void *caster);
extern void _$_t10ApeTRefPtr1Z11AglMaterial(void *reference, int flags);
extern void _$_t10ApeTRefPtr1Z10AglSubMesh(void *reference, int flags);
extern void _$_10ApeBaseObj(void *self, int flags);

static __inline__ void DestroySlot(AglTopologySlot *slot)
{
    _$_t10ApeTRefPtr1Z11AglMaterial(&slot->material, 2);
    _$_t10ApeTRefPtr1Z10AglSubMesh(&slot->mesh, 2);
}

/* Destruction of the member array, last element first. */
static __inline__ void DestroySlots(AglTopologySlot *slots, int count)
{
    AglTopologySlot *slot;

    if (slots != 0) {
        slot = slots + count;
        while (slots != slot) {
            slot--;
            DestroySlot(slot);
        }
    }
}

void _$_11AglTopology(AglTopology *self, int flags)
{
    self->vtable = _vt$11AglTopology;
    while (--self->slotCount != 0xFFFF) {
        __as__t10ApeTRefPtr1Z10AglSubMeshP10AglSubMesh(&self->slots[self->slotCount].mesh, 0);
        __as__t10ApeTRefPtr1Z11AglMaterialP11AglMaterial(&self->slots[self->slotCount].material, 0);
    }
    if (self->hasShadowCaster)
        DestroyShadowCaster__23AglStencilShadowMgrBaseP15AglShadowCaster(self->shadowCaster);
    DestroySlots(self->slots, 32);
    _$_10ApeBaseObj(self, flags);
}
