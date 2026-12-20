/* Destroy__12ApeArrayBase -- 92 bytes. FE.REL 0x09ACE8 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x40; 3 of 23 words differ.
 * Everything matches except the three zeroing stores after the call. The
 * compiler emits the count halfword first, then the item pointer, then the
 * capacity; the retail stores the item pointer, then the capacity, then the
 * count, which is the source order. Mismatch class: store scheduling order.
 *
 * Releases the array's item block through the allocator's virtual free
 * function, then clears the item pointer, capacity and count, all inside
 * the non-null branch.
 *
 * Reopen with the clearing done through small inline setters or a different
 * field access path, such as writing the halfwords through a separate
 * pointer, so the scheduler keeps the source order; or when the real array
 * type layout is known.
 */
struct ApeArrayBase {
    void *m_items;              /* 0x00 */
    unsigned short m_count;     /* 0x04 */
    unsigned short m_capacity;  /* 0x06 */
    unsigned int m_flags;       /* 0x08 */
    char pad_0C[4];             /* 0x0C */
    void *m_allocator;          /* 0x10 */
};

typedef void (*ApeArrayFreeFn)(void *self, void *items, unsigned int size);

void Destroy__12ApeArrayBase(struct ApeArrayBase *self)
{
    if (self->m_items != 0) {
        void *alloc = self->m_allocator;
        char *vt = *(char **)alloc;
        short adj = *(short *)(vt + 0x18);
        ApeArrayFreeFn fn = *(ApeArrayFreeFn *)(vt + 0x1C);

        fn((char *)alloc + adj, self->m_items, self->m_flags & 0x3FFFFFFF);
        self->m_items = 0;
        self->m_capacity = 0;
        self->m_count = 0;
    }
}
