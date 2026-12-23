/* CloneLightsAndParticleChildrenDefs__18ApeGeomInstanceMgrP6ApeObj -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives every light and particle emitter of an object tree a definition of its
 * own, cloned from the shared one.
 */

typedef struct ApeIDefBase ApeIDefBase;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)(void *self, ApeIDefBase *def);
} VMethod;

typedef struct ApeObj {
    short refCount;                         /* 0x00 */
    unsigned short type : 6;                 /* 0x02 */
    unsigned int id : 22;                   /* 0x04 */
    unsigned int flags : 4;
    void *tag;                              /* 0x08 */
    const VMethod *vtbl;                    /* 0x0C */
    char pad_10[0xBC];
    ApeIDefBase *def;                       /* 0xCC */
    char pad_D0[0x28];
    struct ApeObj *nextSibling;             /* 0xF8 */
    struct ApeObj *firstChild;              /* 0xFC */
} ApeObj;

static __inline__ unsigned int GetType(const ApeObj *object)
{
    return object->type;
}

extern ApeIDefBase *Clone__11ApeLightDef(ApeIDefBase *def);
extern ApeIDefBase *Clone__13ApeEmitterDef(ApeIDefBase *def);

extern void CloneLightsAndParticleChildrenDefs__18ApeGeomInstanceMgrP6ApeObj(ApeObj *object);

/* The same for another branch of the tree, if there is one. */
static __inline__ void CloneDefs(ApeObj *object)
{
    if (object != 0)
        CloneLightsAndParticleChildrenDefs__18ApeGeomInstanceMgrP6ApeObj(object);
}

void CloneLightsAndParticleChildrenDefs__18ApeGeomInstanceMgrP6ApeObj(ApeObj *object)
{
    if (GetType(object) == 7) {
        const VMethod *setDef = &object->vtbl[9];

        setDef->func((char *)object + setDef->delta, Clone__11ApeLightDef(object->def));
    }
    if (GetType(object) == 8) {
        const VMethod *setDef = &object->vtbl[9];

        setDef->func((char *)object + setDef->delta, Clone__13ApeEmitterDef(object->def));
    }
    CloneDefs(object->nextSibling);
    CloneDefs(object->firstChild);
}
