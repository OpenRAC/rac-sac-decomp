/* Release__15AglPrimMeshBase -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the owned mesh through its virtual method and clears the pointer,
 * then deletes the object itself through the safe-delete helper.
 */

struct VtblEntry {
    short delta;                /* 0x0 */
    short index;                /* 0x2 */
    void (*func)(void *);       /* 0x4 */
};

struct AglPrimMesh {
    char pad_00[0xC];
    struct VtblEntry *vtbl;     /* 0x0C */
};

struct AglPrimMeshBase {
    struct AglPrimMesh *mesh;   /* 0x00 */
};

extern void _$_15AglPrimMeshBase(struct AglPrimMeshBase *self, int in_charge);

static __inline__ void SafeDelete(struct AglPrimMeshBase **object)
{
    struct AglPrimMeshBase *base = *object;

    if (base) {
        _$_15AglPrimMeshBase(base, 3);
        *object = 0;
    }
}

void Release__15AglPrimMeshBase(struct AglPrimMeshBase *self)
{
    struct AglPrimMesh *mesh = self->mesh;

    if (mesh) {
        struct VtblEntry *e = &mesh->vtbl[2];
        e->func((char *)mesh + e->delta);
        self->mesh = 0;
    }
    SafeDelete(&self);
}
