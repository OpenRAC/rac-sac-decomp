/* RemoveFirstElement__t12ApeFixedList1Z10MCMgrState -- 648 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes the first element of the fixed list and appends its node to the free
 * list, logging a warning when the list is empty.
 *
 * The retail code clears each handle before storing its halves, clears the handle
 * of the next element before both branches overwrite it, never reads the handle
 * that the removal returns, and tests the count for zero twice.
 */

typedef struct MCMgrState {
    int value;
} MCMgrState;

typedef union ApeDataHandle {
    unsigned int raw;
    struct {
        unsigned short index;       /* 0x00 */
        unsigned short id;          /* 0x02 */
    } part;
} ApeDataHandle;

typedef struct ListElement {
    int prev;                       /* 0x00 */
    int next;                       /* 0x04 */
    MCMgrState data;                /* 0x08 */
    unsigned int isFree : 1;        /* 0x0C */
    unsigned int id : 16;
    unsigned int unused : 15;
} ListElement;

typedef struct ApeFixedList {
    int freeHead;                   /* 0x00 */
    int freeTail;                   /* 0x04 */
    int head;                       /* 0x08 */
    int tail;                       /* 0x0C */
    int count;                      /* 0x10 */
    int freeCount;                  /* 0x14 */
    int capacity;                   /* 0x18 */
    ListElement *elements;          /* 0x1C */
    unsigned char canExpand;        /* 0x20 */
} ApeFixedList;

extern const char D_FE_0011B4A0[];

extern void Warn__6ApeLogPCce(const char *format, ...);

static __inline__ unsigned short GetIndexOf(const ApeDataHandle *handle)
{
    return handle->part.index;
}

static __inline__ void ClearHandle(ApeDataHandle *handle)
{
    handle->raw = 0;
    handle->part.id = 0;
}

static __inline__ void SetHandle(ApeDataHandle *handle, unsigned short index, unsigned short id)
{
    handle->raw = 0;
    handle->part.index = index;
    handle->part.id = id;
}

static __inline__ ApeDataHandle GetHead(ApeFixedList *self)
{
    ApeDataHandle handle;

    if (self->count == 0) {
        ClearHandle(&handle);
    } else {
        SetHandle(&handle, self->head, self->elements[self->head].id);
    }
    return handle;
}

static __inline__ ApeDataHandle MakeHandle(unsigned short index, unsigned short id)
{
    ApeDataHandle handle;

    SetHandle(&handle, index, id);
    return handle;
}

static __inline__ ApeDataHandle HandleAt(ApeFixedList *self, unsigned short index)
{
    return MakeHandle(index, self->elements[index].id);
}

static __inline__ ApeDataHandle Remove(ApeFixedList *self, ApeDataHandle where)
{
    if (self->count == 0) {
        ApeDataHandle none;

        Warn__6ApeLogPCce(D_FE_0011B4A0);
        ClearHandle(&none);
        return none;
    } else {
        ApeDataHandle next;

        if (GetIndexOf(&where) != self->head) {
            self->elements[self->elements[GetIndexOf(&where)].prev].next = self->elements[GetIndexOf(&where)].next;
        } else {
            self->head = self->elements[GetIndexOf(&where)].next;
        }
        ClearHandle(&next);
        if (GetIndexOf(&where) != self->tail) {
            self->elements[self->elements[GetIndexOf(&where)].next].prev = self->elements[GetIndexOf(&where)].prev;
            next = HandleAt(self, self->elements[GetIndexOf(&where)].next);
        } else {
            next = MakeHandle(-1, 0);
            self->tail = self->elements[GetIndexOf(&where)].prev;
        }
        if (self->freeTail != -1) {
            self->elements[self->freeTail].next = GetIndexOf(&where);
            self->elements[GetIndexOf(&where)].prev = self->freeTail;
            self->elements[GetIndexOf(&where)].next = -1;
            self->elements[GetIndexOf(&where)].isFree = 1;
            self->elements[GetIndexOf(&where)].id = 0;
            self->freeTail = GetIndexOf(&where);
        } else {
            self->elements[GetIndexOf(&where)].prev = -1;
            self->elements[GetIndexOf(&where)].next = -1;
            self->elements[GetIndexOf(&where)].isFree = 1;
            self->elements[GetIndexOf(&where)].id = 0;
            self->freeHead = self->freeTail = GetIndexOf(&where);
        }
        self->count--;
        self->freeCount++;
        if (self->count == 0) {
            self->tail = -1;
            self->head = -1;
        }
        return next;
    }
}

void RemoveFirstElement__t12ApeFixedList1Z10MCMgrState(ApeFixedList *self)
{
    Remove(self, GetHead(self));
}
