/* Clone__17ApeCameraInstanceQ26ApeObj11ECloneFlags -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a new camera instance from the definition of this one, copies this camera
 * into it, clones the children, and returns the new camera.
 */

struct ApeCameraInstance {
    char pad_00[0xCC];
    void *def;                            /* 0xCC */
};

extern struct ApeCameraInstance *Create__20ApeCameraInstanceMgrP11ApeIDefBase(void *def);
extern void Copy__17ApeCameraInstanceRC17ApeCameraInstance(struct ApeCameraInstance *dst, struct ApeCameraInstance *src);
extern struct ApeCameraInstance *CloneChildren__11ApeInstanceQ26ApeObj11ECloneFlagsP11ApeInstance(struct ApeCameraInstance *self, int flags, struct ApeCameraInstance *other);

struct ApeCameraInstance *Clone__17ApeCameraInstanceQ26ApeObj11ECloneFlags(struct ApeCameraInstance *self, int flags)
{
    struct ApeCameraInstance *clone;

    clone = Create__20ApeCameraInstanceMgrP11ApeIDefBase(self->def);
    Copy__17ApeCameraInstanceRC17ApeCameraInstance(clone, self);
    CloneChildren__11ApeInstanceQ26ApeObj11ECloneFlagsP11ApeInstance(self, flags, clone);
    return clone;
}
