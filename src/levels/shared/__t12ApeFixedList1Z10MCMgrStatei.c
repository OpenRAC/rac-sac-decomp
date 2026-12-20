/* __t12ApeFixedList1Z10MCMgrStatei -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor for the memory card manager's fixed list: clears the header,
 * allocates the element storage when a capacity is given, sets the owned
 * flag, and initializes the list when it has elements.
 */

struct StateFixedList {
    int x00;
    int x04;
    int x08;
    int x0C;
    int x10;
    int x14;
    int capacity;          /* 0x18 */
    void *entries;         /* 0x1C */
    unsigned char owned;   /* 0x20 */
};

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void InitialList__t12ApeFixedList1Z10MCMgrState(struct StateFixedList *self);

struct StateFixedList *__t12ApeFixedList1Z10MCMgrStatei(struct StateFixedList *self, int count)
{
    void *storage;

    self->x00 = 0;
    self->x04 = 0;
    self->x08 = 0;
    self->x0C = 0;
    self->x10 = 0;
    self->x14 = 0;
    self->capacity = count;
    if (count != 0) {
        storage = _Alloc__6ApeMemUi10ApeMemPooli(count << 4, 0, 16);
    } else {
        storage = 0;
    }
    self->entries = storage;
    self->owned = 1;
    if (count != 0) {
        InitialList__t12ApeFixedList1Z10MCMgrState(self);
    }
    return self;
}
