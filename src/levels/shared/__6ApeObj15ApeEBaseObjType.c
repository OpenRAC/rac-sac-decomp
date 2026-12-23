/* __6ApeObj15ApeEBaseObjType -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs an object of the given type: the base part takes the next unique
 * id and no tag, then the object is reset.
 */

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeBaseObj {
    short refCount;                 /* 0x00 */
    unsigned int type : 6;          /* 0x02 */
    unsigned int id : 22;           /* 0x04 */
    unsigned int flags : 4;
    void *tag;                      /* 0x08 */
    const VMethod *vtbl;            /* 0x0C */
} ApeBaseObj;

typedef struct ApeObj {
    ApeBaseObj base;                /* 0x00 */
    char pad_10[0x97];
    char name[0x59];                /* 0xA7 */
    int field_100;                  /* 0x100 */
    int field_104;                  /* 0x104 */
} ApeObj;

typedef struct ApeBaseObjStatics {
    unsigned int uniqueID;
} ApeBaseObjStatics;

extern ApeBaseObjStatics _10ApeBaseObj$s_uniqueID;
extern const VMethod _vt$10ApeBaseObj[];
extern const VMethod _vt$6ApeObj[];
extern void *__t10ApeTRefPtr1Z6ApeTagP6ApeTag(void **self, void *tag);
extern void Reset__6ApeObj(ApeObj *self);

static __inline__ void ConstructBaseObj(ApeBaseObj *self, int type)
{
    self->refCount = 1;
    self->type = type;
    self->vtbl = _vt$10ApeBaseObj;
    self->id = ++_10ApeBaseObj$s_uniqueID.uniqueID;
    self->flags = 0;
    __t10ApeTRefPtr1Z6ApeTagP6ApeTag(&self->tag, 0);
}

ApeObj *__6ApeObj15ApeEBaseObjType(ApeObj *self, int type)
{
    ConstructBaseObj(&self->base, type);
    self->base.vtbl = _vt$6ApeObj;
    self->name[0] = 0;
    self->field_100 = 0;
    self->field_104 = 0;
    Reset__6ApeObj(self);
    return self;
}
