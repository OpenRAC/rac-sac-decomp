/* ForAllInHierarchy__6ApeObjPFR6ApeObjPv_bPvb -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls a visitor on an object, if asked, and then on everything below it, depth
 * first, until a visitor returns false.
 */

typedef struct ApeObj {
    char pad_00[0xF8];
    struct ApeObj *nextSibling;     /* 0xF8 */
    struct ApeObj *firstChild;      /* 0xFC */
} ApeObj;

typedef int (*ApeObjVisitor)(ApeObj *object, void *data);

/* A small stack of objects still to be visited. */
typedef struct ObjStack {
    int capacity;                   /* 0x00 */
    int top;                        /* 0x04: -1 when empty */
    ApeObj *items[10];              /* 0x08 */
} ObjStack;

static __inline__ void InitStack(ObjStack *stack)
{
    stack->capacity = 10;
    stack->top = -1;
}

static __inline__ void Push(ObjStack *stack, ApeObj *object)
{
    if (stack->top < stack->capacity)
        stack->items[++stack->top] = object;
}

static __inline__ ApeObj *Pop(ObjStack *stack)
{
    if (stack->top >= 0)
        return stack->items[stack->top--];
    return stack->items[0];
}

int ForAllInHierarchy__6ApeObjPFR6ApeObjPv_bPvb(ApeObj *self, ApeObjVisitor visit, void *data,
                                                int includeSelf)
{
    ObjStack stack;
    ApeObj *object;

    InitStack(&stack);
    if (includeSelf) {
        if (!visit(self, data))
            return 0;
    }
    object = self->firstChild;
    if (object != 0) {
        Push(&stack, 0);
        Push(&stack, object);
        while ((object = Pop(&stack)) != 0) {
            if (!visit(object, data))
                return 0;
            if (object->nextSibling != 0)
                Push(&stack, object->nextSibling);
            if (object->firstChild != 0)
                Push(&stack, object->firstChild);
        }
    }
    return 1;
}
