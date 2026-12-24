/* GCS_PlayerMissileDestroy__FP22GCS_PlayerMissileActor -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the smoke trail of a player missile, then hides its object and runs the object's
 * attached hook.
 */

struct GCS_FIRECRACKER_SortedTrailActor;

struct ApeObjHook {
    char pad_00[0x10];
    short f_10;               /* adjustment to the object pointer */
    char pad_12[2];
    void (*f_14)(void *self); /* 0x14 */
};

struct ApeObj {
    char pad_00[0x0C];
    struct ApeObjHook *hook;  /* 0x0C */
};

struct GCS_PlayerMissileActor {
    char pad_00[0x58];
    struct GCS_FIRECRACKER_SortedTrailActor *trail; /* 0x58 */
    char pad_5C[0x2C];
    struct ApeObj *obj;       /* 0x88 */
};

extern void GCS_FIRECRACKER_ReleaseTrail__FP32GCS_FIRECRACKER_SortedTrailActor(struct GCS_FIRECRACKER_SortedTrailActor *trail);
extern void SetVisible__6ApeObjbT1(struct ApeObj *obj, int visible, int recurse);

void GCS_PlayerMissileDestroy__FP22GCS_PlayerMissileActor(struct GCS_PlayerMissileActor *self)
{
    if (self->trail != 0) {
        GCS_FIRECRACKER_ReleaseTrail__FP32GCS_FIRECRACKER_SortedTrailActor(self->trail);
    }
    if (self->obj != 0) {
        SetVisible__6ApeObjbT1(self->obj, 0, 0);
        self->obj->hook->f_14((char *)self->obj + self->obj->hook->f_10);
    }
}
