/* GCS_AsteroidDestroy__FP17GCSASTEROID_Actor -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hides the asteroid's object and runs the object's attached hook, when the
 * actor has an object.
 */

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

struct GCSASTEROID_Actor {
    char pad_00[0x54];
    struct ApeObj *obj;       /* 0x54 */
};

extern void SetVisible__6ApeObjbT1(struct ApeObj *obj, int visible, int flag);

void GCS_AsteroidDestroy__FP17GCSASTEROID_Actor(struct GCSASTEROID_Actor *self)
{
    if (self->obj != 0) {
        SetVisible__6ApeObjbT1(self->obj, 0, 0);
        self->obj->hook->f_14((char *)self->obj + self->obj->hook->f_10);
    }
}
