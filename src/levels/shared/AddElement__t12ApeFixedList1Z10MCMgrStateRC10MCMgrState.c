/* AddElement__t12ApeFixedList1Z10MCMgrStateRC10MCMgrState -- 848 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Inserts a copy of a memory card manager state in front of the first element
 * of the fixed list and returns its handle. A full list is doubled when it may
 * grow, otherwise a warning is logged and the handle is empty.
 * The retail code itself clears each handle as a whole before it stores the
 * two halves, so the first store is overwritten.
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

typedef struct IdCounter {
    unsigned int value;
} IdCounter;

extern IdCounter _13ApeDataHandle$AUTO_ID_COUNTER;
extern const char D_FE_0011B3D8[];  /* "Warning! Cannot insert more element in the fixed list!" */

extern void Warn__6ApeLogPCce(const char *format, ...);
extern void Expand__t12ApeFixedList1Z10MCMgrStatei(ApeFixedList *self, int capacity);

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

static __inline__ unsigned short NewHandle(ApeDataHandle *handle, unsigned short index)
{
    handle->raw = 0;
    handle->part.index = index;
    if (++_13ApeDataHandle$AUTO_ID_COUNTER.value > 0xFFFF) {
        _13ApeDataHandle$AUTO_ID_COUNTER.value = 1;
    }
    return handle->part.id = _13ApeDataHandle$AUTO_ID_COUNTER.value;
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

static __inline__ ApeDataHandle InsertBefore(ApeFixedList *self, const MCMgrState *data, ApeDataHandle where)
{
    if (self->count == self->capacity) {
        if (!self->canExpand) {
            ApeDataHandle none;

            Warn__6ApeLogPCce(D_FE_0011B3D8);
            ClearHandle(&none);
            return none;
        }
        Expand__t12ApeFixedList1Z10MCMgrStatei(self, self->count * 2);
    }
    if (self->count == 0) {
        ApeDataHandle handle;

        if (self->elements[self->freeHead].next != -1) {
            self->elements[self->elements[self->freeHead].next].prev = -1;
        }
        self->head = self->freeHead;
        self->tail = self->freeHead;
        self->freeHead = self->elements[self->freeHead].next;
        self->elements[self->head].next = -1;
        self->elements[self->head].prev = -1;
        self->elements[self->head].data = *data;
        self->elements[self->head].isFree = 0;
        self->count++;
        self->freeCount--;
        self->elements[self->head].id = NewHandle(&handle, self->head);
        return handle;
    } else {
        ApeDataHandle handle;
        int added = self->freeHead;

        if (self->freeCount != 1) {
            self->freeHead = self->elements[added].next;
        } else {
            self->freeTail = self->freeHead = -1;
        }
        self->elements[added].data = *data;
        self->elements[added].isFree = 0;
        self->elements[added].next = GetIndexOf(&where);
        if (GetIndexOf(&where) != self->head) {
            self->elements[added].prev = self->elements[GetIndexOf(&where)].prev;
        } else {
            self->elements[added].prev = -1;
        }
        if (GetIndexOf(&where) != self->head) {
            self->elements[self->elements[GetIndexOf(&where)].prev].next = added;
        }
        self->elements[GetIndexOf(&where)].prev = added;
        if (GetIndexOf(&where) == self->head) {
            self->head = added;
        }
        self->count++;
        self->freeCount--;
        self->elements[added].id = NewHandle(&handle, added);
        return handle;
    }
}

ApeDataHandle AddElement__t12ApeFixedList1Z10MCMgrStateRC10MCMgrState(ApeFixedList *self, const MCMgrState *data)
{
    return InsertBefore(self, data, GetHead(self));
}
