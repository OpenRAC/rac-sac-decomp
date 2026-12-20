/* _Create__11ApeInstanceP11ApeIDefBase -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates an instance from a definition: resets the instance through its
 * virtual, copies the definition's name and light group, and allocates a
 * light object when the instance uses one and has none yet.
 */

struct ApeIDefBase;

typedef struct ApeInstanceVtable {
    char pad_00[0x48];
    short resetDelta;                       /* 0x48 */
    short pad_4A;                           /* 0x4A */
    void (*reset)(void *self, struct ApeIDefBase *def); /* 0x4C */
} ApeInstanceVtable;

typedef struct ApeInstance {
    char pad_00[0xC];
    ApeInstanceVtable *vtable;              /* 0x0C */
    char pad_10[0x100];
    void *light;                            /* 0x110 */
    unsigned int hasLight;                  /* 0x114 */
} ApeInstance;

typedef struct ApeIDefBaseVtable {
    char pad_00[0x18];
    short nameDelta;                        /* 0x18 */
    short pad_1A;                           /* 0x1A */
    const char *(*getName)(void *self);     /* 0x1C */
} ApeIDefBaseVtable;

typedef struct ApeIDefBase {
    char pad_00[0xC];
    ApeIDefBaseVtable *vtable;              /* 0x0C */
    char pad_10[0x58];
    unsigned int lightGroup;                /* 0x68 */
} ApeIDefBase;

extern void SetName__6ApeObjPCcb(ApeInstance *self, const char *name, int flag);
extern void SetLightGroup__11ApeInstanceUi(ApeInstance *self, unsigned int group);
extern void *Create__11AglLightMgr(void);

void _Create__11ApeInstanceP11ApeIDefBase(ApeInstance *self, ApeIDefBase *def)
{
    self->vtable->reset((char *)self + self->vtable->resetDelta, def);
    SetName__6ApeObjPCcb(self, def->vtable->getName((char *)def + def->vtable->nameDelta), 1);
    SetLightGroup__11ApeInstanceUi(self, def->lightGroup);
    if (self->hasLight) {
        if (!self->light) {
            self->light = Create__11AglLightMgr();
        }
    }
}
