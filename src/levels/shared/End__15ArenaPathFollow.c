/* End__15ArenaPathFollow -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the held path, tells the followed object that the path ended, and
 * clears the handle.
 */
typedef struct APF_Owner {
    char pad_00[0x10];
    void *ctx;                  /* 0x10 */
} APF_Owner;

typedef struct APF_Obj {
    char pad_00[0x18];
    int (*fn)(void *, int);    /* 0x18 */
} APF_Obj;

typedef struct APF_Self {
    char pad_00[0x4];
    APF_Owner *owner;           /* 0x04 */
    char pad_08[0x8];
    APF_Obj *obj;               /* 0x10 */
    char pad_14[0x4];
    void *path;                 /* 0x18 */
} APF_Self;

extern void Arena5Controller_ReleasePath__FP5Curve(void *path);

void End__15ArenaPathFollow(APF_Self *self)
{
    if (self->path != 0) {
        Arena5Controller_ReleasePath__FP5Curve(self->path);
    }
    self->obj->fn(self->owner->ctx, -2);
    self->path = 0;
}
