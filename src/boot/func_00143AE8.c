/* func_00143AE8 -- 144 bytes.
 *
 * A function of the boot executable at 0x00143AE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Takes the object out of the two lists it is linked in and puts it at the
 * front of the list at offset 0x320 of its system. The second link is reset
 * and its number set to all ones. Returns 37 for an object without a system,
 * otherwise 0.
 */

typedef struct Link {
    struct Link *next;
    struct Link *previous;
    void *data;
    unsigned int number;
} Link;
typedef struct System {
    char pad_00[0x320];
    Link freeList;
} System;
typedef struct Channel {
    Link link;
    Link sortedLink;
    char pad_20[0x0C];
    System *system;
} Channel;

static __inline__ void Remove(Link *self)
{
    self->previous->next = self->next;
    self->next->previous = self->previous;
    self->previous = self;
    self->next = self;
}

static __inline__ void Reset(Link *self)
{
    Remove(self);
    self->number = 0xFFFFFFFF;
    self->data = 0;
}

static __inline__ void InsertAfter(Link *self, Link *head)
{
    self->next = head->next;
    self->previous = head;
    self->next->previous = self;
    self->previous->next = self;
}

int func_00143AE8(Channel *self)
{
    System *system = self->system;
    if (!system) return 37;
    Reset(&self->sortedLink);
    Remove(&self->link);
    self->link.data = 0;
    InsertAfter(&self->link, &system->freeList);
    return 0;
}
