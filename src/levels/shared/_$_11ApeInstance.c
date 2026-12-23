/* _$_11ApeInstance -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Instance destructor: installs the instance vtable, releases the light,
 * skeleton and child object it owns, then runs the base object destructor.
 */

typedef struct ApeChildVtable {
    char pad_00[0x10];
    short dtorDelta;                        /* 0x10 */
    short pad_12;                           /* 0x12 */
    void (*dtor)(void *self);               /* 0x14 */
} ApeChildVtable;

typedef struct ApeChild {
    ApeChildVtable *vtable;                 /* 0x00 */
} ApeChild;

typedef struct ApeInstance {
    char pad_00[0xC];
    void *vtable;                           /* 0x0C */
    char pad_10[0x100];
    void *light;                            /* 0x110 */
    char pad_114[0x8];
    void *skeleton;                         /* 0x11C */
    ApeChild *child;                        /* 0x120 */
} ApeInstance;

extern char _vt$11ApeInstance[];
extern void Release__8AglLight(void *light);
extern void Release__11ApeSkeleton(void *skeleton);
extern void _$_6ApeObj(void *self, int flags);

void _$_11ApeInstance(ApeInstance *self, int flags)
{
    self->vtable = _vt$11ApeInstance;
    if (self->light) {
        Release__8AglLight(self->light);
        self->light = 0;
    }
    if (self->skeleton) {
        Release__11ApeSkeleton(self->skeleton);
        self->skeleton = 0;
    }
    if (self->child) {
        self->child->vtable->dtor((char *)self->child + self->child->vtable->dtorDelta);
        self->child = 0;
    }
    _$_6ApeObj(self, flags);
}
