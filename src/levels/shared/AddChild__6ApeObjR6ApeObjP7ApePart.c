/* AddChild__6ApeObjR6ApeObjP7ApePart -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches a child object: when the child already has a part, logs a message
 * and forwards to the part's handler; otherwise links the child in as the
 * first child of this object and marks this object dirty.
 */

struct ApeObj;
struct ApePart;

struct ApePartDesc {
    char pad_00[0x30];
    short adj;                                  /* 0x30 */
    void (*handler)(void *self, struct ApeObj *child);  /* 0x34 */
};

struct ApePart {
    char pad_00[0xC];
    struct ApePartDesc *desc;                   /* 0x0C */
};

struct ApeObj {
    char pad_00[0xF0];
    struct ApePart *part;                       /* 0xF0 */
    char pad_F4[0x8];
    struct ApeObj *first_child;                 /* 0xFC */
};

extern char D_FE_00134B90[];
extern void Printf__6ApeLogPCce(const char *fmt, ...);
extern void SetParent__6ApeObjP6ApeObjP7ApePart(struct ApeObj *child, struct ApeObj *parent, struct ApePart *part);
extern void SetSibling__6ApeObjP6ApeObj(struct ApeObj *self, struct ApeObj *sibling);
extern void SetChild__6ApeObjP6ApeObj(struct ApeObj *self, struct ApeObj *child);
extern void Dirty__6ApeObj(struct ApeObj *self);

void AddChild__6ApeObjR6ApeObjP7ApePart(struct ApeObj *self, struct ApeObj *child, struct ApePart *part)
{
    if (child->part != 0) {
        Printf__6ApeLogPCce(D_FE_00134B90);
        child->part->desc->handler((char *)child->part + child->part->desc->adj, child);
    } else {
        SetParent__6ApeObjP6ApeObjP7ApePart(child, self, part);
        SetSibling__6ApeObjP6ApeObj(child, self->first_child);
        SetChild__6ApeObjP6ApeObj(self, child);
        Dirty__6ApeObj(self);
    }
}
