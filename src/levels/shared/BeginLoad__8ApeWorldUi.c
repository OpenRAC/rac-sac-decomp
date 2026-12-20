/* BeginLoad__8ApeWorldUi -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates a 0x90-byte world object, constructs it for the given world id,
 * marks it as loading, and attaches its cooked buffer set.
 *
 * Adapted from rac-sac-decomp src/levels/shared/BeginLoad__12ApeLevelInst.c.
 */

typedef struct ApeCookedBuffers {
    char pad_00[0x30];
} ApeCookedBuffers;

typedef struct ApeWorld {
    char pad_00[0x5C];
    unsigned int flags;             /* +0x5C */
    ApeCookedBuffers cookedBuffers; /* +0x60 */
} ApeWorld;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern ApeWorld *__8ApeWorldUi(ApeWorld *self, unsigned int worldId);
extern void SetIsLoading__6ApeObjb(int isLoading);
extern void SetLoadingCookedBuffers__16ApeCookedBuffersP16ApeCookedBuffers(ApeCookedBuffers *buffers);

ApeWorld *BeginLoad__8ApeWorldUi(unsigned int worldId)
{
    ApeWorld *world = __8ApeWorldUi(_Alloc__6ApeMemUi10ApeMemPooli(0x90, 0, 0x10), worldId);

    world->flags |= 1;
    SetIsLoading__6ApeObjb(1);
    SetLoadingCookedBuffers__16ApeCookedBuffersP16ApeCookedBuffers(&world->cookedBuffers);
    return world;
}
