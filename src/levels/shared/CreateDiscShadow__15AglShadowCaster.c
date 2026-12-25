/* CreateDiscShadow__15AglShadowCaster -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the caster as a disc shadow and gives it one empty shadow volume
 * mesh.
 */

typedef struct AglShadowVolumeMesh {
    void *mesh;                 /* 0x00 */
    short unk_04;               /* 0x04 */
    char unk_06;                /* 0x06 */
    struct AglShadowVolumeMesh *next; /* 0x08 */
} AglShadowVolumeMesh;

typedef struct AglTopology AglTopology;

typedef struct AglShadowCaster {
    AglTopology *topology;       /* 0x00 */
    AglShadowVolumeMesh *list;  /* 0x04 */
    unsigned char isDisc;       /* 0x08 */
} AglShadowCaster;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern AglShadowVolumeMesh *__19AglShadowVolumeMesh(void *self);

void CreateDiscShadow__15AglShadowCaster(AglShadowCaster *self)
{
    self->isDisc = 1;
    self->list = __19AglShadowVolumeMesh(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(AglShadowVolumeMesh), 0, 16));
    self->list->next = 0;
    self->list->unk_04 = 0;
}
