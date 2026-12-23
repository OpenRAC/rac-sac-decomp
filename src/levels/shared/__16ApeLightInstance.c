/* __16ApeLightInstance -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor for a light instance: sets the base object type, the light
 * vtable and the light flags.
 */

struct VtblEntry;
extern struct VtblEntry _vt$16ApeLightInstance[];

typedef struct ApeInstance ApeInstance;
typedef struct ApeLightInstance ApeLightInstance;

struct ApeInstance {
    char pad_00[0x0C];
    struct VtblEntry *vtbl;         /* +0x0C */
    char pad_10[0x13C - 0x10];
};

struct ApeLightInstance {
    ApeInstance base;               /* +0x000 */
    struct ApeLightSet *owner;      /* +0x13C */
    char pad_140[0x10];
    unsigned char field150;         /* +0x150 */
    unsigned char flag_151 : 1;     /* +0x151 */
} __attribute__((aligned(8)));

extern ApeInstance *__11ApeInstance15ApeEBaseObjType(ApeInstance *self, int type);

ApeLightInstance *__16ApeLightInstance(ApeLightInstance *self)
{
    __11ApeInstance15ApeEBaseObjType(&self->base, 7);
    self->field150 = 3;
    self->base.vtbl = (struct VtblEntry *)_vt$16ApeLightInstance;
    self->flag_151 = 0;
    return self;
}
