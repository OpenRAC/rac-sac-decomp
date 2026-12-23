/* __10ApeBaseObj15ApeEBaseObjType -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor for the base object: sets the header, stores the six-bit
 * object type, installs the vtable, takes the next unique ID and clears
 * the tag reference.
 */

typedef struct ApeBaseObj {
    short refCount;                 /* 0x00 */
    unsigned int type : 6;          /* 0x02 */
    unsigned int field_02_6 : 10;
    unsigned int uniqueID : 22;     /* 0x04 */
    unsigned int state : 4;
    unsigned int field_07_2 : 6;
    void *tag;                      /* 0x08 */
    const void *vtbl;               /* 0x0C */
} ApeBaseObj;

typedef struct ApeBaseObjStatics {
    unsigned int uniqueID;
} ApeBaseObjStatics;

extern const char _vt$10ApeBaseObj[];
extern ApeBaseObjStatics _10ApeBaseObj$s_uniqueID;
extern void *__t10ApeTRefPtr1Z6ApeTagP6ApeTag(void **self, void *tag);

ApeBaseObj *__10ApeBaseObj15ApeEBaseObjType(ApeBaseObj *self, unsigned int type)
{
    self->refCount = 1;
    self->type = type;
    self->vtbl = _vt$10ApeBaseObj;
    self->uniqueID = ++_10ApeBaseObj$s_uniqueID.uniqueID;
    self->state = 0;
    __t10ApeTRefPtr1Z6ApeTagP6ApeTag(&self->tag, 0);
    return self;
}
