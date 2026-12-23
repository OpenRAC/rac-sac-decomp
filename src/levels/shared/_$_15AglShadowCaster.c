/* _$_15AglShadowCaster -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shadow caster destructor: unlinks and deletes every shadow volume mesh of
 * the list, then frees the object when in_charge bit 0 is set.
 */

typedef struct AglShadowMeshNode {
    char pad_00[8];
    struct AglShadowMeshNode *next; /* 0x08 */
} AglShadowMeshNode;

typedef struct AglShadowCaster {
    int unk_00;
    AglShadowMeshNode *list; /* 0x04 */
} AglShadowCaster;

extern void _$_19AglShadowVolumeMesh(AglShadowMeshNode *self, int in_charge);
extern void _Free__6ApeMemPv10ApeMemPool(void *self, int pool);

void _$_15AglShadowCaster(AglShadowCaster *self, int in_charge)
{
    do {
        AglShadowMeshNode *mesh = self->list;

        self->list = mesh->next;
        if (mesh != 0)
            _$_19AglShadowVolumeMesh(mesh, 3);
    } while (self->list != 0);
    if (in_charge & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
