/* UnmountDirectory__10ApeZipFileUs -- 124 bytes. FE.REL 0x0A24E0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x4; 8 of 31 words differ.
 * Retail loads the high part of the directory-list address before masking
 * the slot argument and uses different registers for the index and the item
 * array. The compiled code masks first, with the same operations in a
 * different order and register assignment. Mismatch class: register
 * allocation and scheduling.
 *
 * Closes the zip directory node at a 1-based slot, removes it from the
 * directory list, frees it, and returns 1; returns 0 if the slot is empty.
 *
 * Reopen with the static list accessed directly in each use instead of
 * through a local alias, and the index expression written inline, since
 * retail's load order suggests the list base is not held in a named
 * pointer.
 */
struct ApeArray {
    void **items;
    unsigned short count;
};

struct ApeZipDirectoryNode;

extern struct ApeArray _10ApeZipFile$s_directoryList;
extern void Close__19ApeZipDirectoryNode(struct ApeZipDirectoryNode *self);
extern void Delete__t9ApeTArray1ZP19ApeZipDirectoryNodei(struct ApeArray *self, int index);
extern void _Free__6ApeMemPv10ApeMemPool(void *ptr, void *pool);

int UnmountDirectory__10ApeZipFileUs(unsigned short slot)
{
    struct ApeArray *list = &_10ApeZipFile$s_directoryList;
    int index = slot - 1;
    struct ApeZipDirectoryNode *node;

    node = (struct ApeZipDirectoryNode *)list->items[index];
    if (!node)
        return 0;
    Close__19ApeZipDirectoryNode(node);
    Delete__t9ApeTArray1ZP19ApeZipDirectoryNodei(list, index);
    _Free__6ApeMemPv10ApeMemPool(node, 0);
    return 1;
}
