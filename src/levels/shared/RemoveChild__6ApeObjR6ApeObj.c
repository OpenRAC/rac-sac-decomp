/* RemoveChild__6ApeObjR6ApeObj -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a child out of the list of children of this object and clears its
 * parent and sibling; logs a message when the object is not its parent.
 */

struct ApePart;

typedef struct ApeObjVtable {
    char pad_00[0x18];
    short getNameAdjust;            /* 0x18 */
    short getNameIndex;             /* 0x1A */
    const char *(*getName)(const void *self);   /* 0x1C */
} ApeObjVtable;

typedef struct ApeObj {
    char pad_00[0xC];
    const ApeObjVtable *vtable;     /* 0x0C */
    char pad_10[0xE0];
    struct ApeObj *parent;          /* 0xF0 */
    char pad_F4[0x4];
    struct ApeObj *sibling;         /* 0xF8 */
    struct ApeObj *firstChild;      /* 0xFC */
} ApeObj;

extern const char D_FE_00134BC0[];

extern void Printf__6ApeLogPCce(const char *format, ...);
extern void SetChild__6ApeObjP6ApeObj(ApeObj *self, ApeObj *child);
extern void SetParent__6ApeObjP6ApeObjP7ApePart(ApeObj *self, ApeObj *parent, struct ApePart *part);
extern void SetSibling__6ApeObjP6ApeObj(ApeObj *self, ApeObj *sibling);

static __inline__ const char *GetName(const ApeObj *obj)
{
    return obj->vtable->getName((const char *)obj + obj->vtable->getNameAdjust);
}

void RemoveChild__6ApeObjR6ApeObj(ApeObj *self, ApeObj *child)
{
    if (self != child->parent) {
        Printf__6ApeLogPCce(D_FE_00134BC0, GetName(child), GetName(self));
    } else if (self->firstChild == child) {
        SetChild__6ApeObjP6ApeObj(self, child->sibling);
        SetParent__6ApeObjP6ApeObjP7ApePart(child, 0, 0);
        SetSibling__6ApeObjP6ApeObj(child, 0);
    } else {
        ApeObj *current;

        for (current = self->firstChild; current != 0; current = current->sibling) {
            if (current->sibling == child) {
                SetSibling__6ApeObjP6ApeObj(current, child->sibling);
                SetParent__6ApeObjP6ApeObjP7ApePart(child, 0, 0);
                SetSibling__6ApeObjP6ApeObj(child, 0);
                break;
            }
        }
    }
}
