/* Spawn__15OmniKeyLockItemP4MobyT1 -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls the item's own virtual spawn method with the second moby, then
 * stores the first moby in the item. The result of the virtual method is
 * dropped.
 */

struct Moby;
struct OmniKeyLockItem;

typedef struct OmniKeyLockItemVtbl {
    char pad_00[0x18];                                                  /* 0x00 */
    short spawn_delta;                                                  /* 0x18 */
    short spawn_index;                                                  /* 0x1A */
    int (*spawn)(struct OmniKeyLockItem *self, struct Moby *target);   /* 0x1C */
} OmniKeyLockItemVtbl;

typedef struct OmniKeyLockItem {
    char pad_00[0x08];                  /* 0x00 */
    const OmniKeyLockItemVtbl *vtbl;    /* 0x08 */
    struct Moby *owner;                 /* 0x0C */
} OmniKeyLockItem;

void Spawn__15OmniKeyLockItemP4MobyT1(OmniKeyLockItem *self, struct Moby *owner, struct Moby *target)
{
    const OmniKeyLockItemVtbl *vtbl = self->vtbl;

    vtbl->spawn((OmniKeyLockItem *)((char *)self + vtbl->spawn_delta), target);
    self->owner = owner;
}
