/* Adapted from the measured sibling routine _$_Q23IFF7CReader. */

/* Release the list's element storage, then the list if requested. */

struct StateList {
    unsigned char retained_members[0x1C];
    void *entries;
};

extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

void _$_t12ApeFixedList1Z10MCMgrState(struct StateList *list, int flags)
{
    if (list->entries) {
        _Free__6ApeMemPv10ApeMemPool(list->entries, 0);
        list->entries = 0;
    }
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(list, 0);
}
