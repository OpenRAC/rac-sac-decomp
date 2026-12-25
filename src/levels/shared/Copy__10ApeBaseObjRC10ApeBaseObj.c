/* Copy__10ApeBaseObjRC10ApeBaseObj -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the tag reference of an object; the reference that the assignment
 * returns is not used. The second function destroys the array of the
 * resource singleton when the program ends.
 */

struct ApeTag;
struct ApeArrayBase;

typedef struct ApeTagRef {
    struct ApeTag *object;
} ApeTagRef;

typedef struct ApeBaseObj {
    short refCount;                         /* 0x00 */
    unsigned int flags;                     /* 0x04 */
    ApeTagRef tag;                          /* 0x08 */
    const void *vtbl;                       /* 0x0C */
} ApeBaseObj;

extern struct ApeArrayBase D_FE_00256828;
extern ApeTagRef *__as__t10ApeTRefPtr1Z6ApeTagRCt10ApeTRefPtr1Z6ApeTag(ApeTagRef *self, const ApeTagRef *source);
extern void Destroy__12ApeArrayBase(struct ApeArrayBase *self);

void Copy__10ApeBaseObjRC10ApeBaseObj(ApeBaseObj *self, const ApeBaseObj *source)
{
    __as__t10ApeTRefPtr1Z6ApeTagRCt10ApeTRefPtr1Z6ApeTag(&self->tag, &source->tag);
}

void func_FE_099D48(void)
{
    Destroy__12ApeArrayBase(&D_FE_00256828);
}
