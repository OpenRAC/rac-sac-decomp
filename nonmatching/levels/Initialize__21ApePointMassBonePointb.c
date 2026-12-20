/* Initialize__21ApePointMassBonePointb -- 124 bytes. FE.REL 0x098F08 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x52; 5 of 31 words differ.
 * All the vector copies match. In the flag path, the compiled code loads
 * the zero vector before the store of the previous position and with
 * swapped temporaries, while retail does the store first and loads the zero
 * vector afterwards. Mismatch class is instruction scheduling with a
 * register swap.
 *
 * Re-derives a point-mass bone point from its bone matrices: it multiplies
 * the link matrices, saves the previous position, loads the current
 * position from the extension vector and transforms it, and when the flag
 * is set it also copies the position to the previous one and clears the
 * rest position with a zero vector.
 *
 * Reopen with the zero vector declared non-constant, so the compiler cannot
 * move its load above the earlier store to the bone point, or the copy
 * statements swapped so the rest clearing is not adjacent to the
 * previous-position store.
 */
typedef int u128 __attribute__((mode(TI), aligned(16)));

struct AVec3 {
    float v[4];                  /* 16-byte vector slot */
};

struct AMtx {
    float m[16];
};

struct PMBonePointLink {
    unsigned char pad_00[0x08];
    struct AMtx *mtx;            /* 0x08 */
};

struct ApePointMassBonePoint {
    u128 rest;                   /* 0x00 */
    unsigned char pad_10[0x10];
    u128 cur;                    /* 0x20 */
    unsigned char pad_30[0x10];
    u128 prev;                   /* 0x40 */
    unsigned char pad_50[0x20];
    char *link_a;                /* 0x70 */
    unsigned char pad_74[0x0C];
    u128 ext;                    /* 0x80 */
    struct PMBonePointLink *link_b;  /* 0x90 */
};

extern const u128 _10AVec3Const$ZERO;
extern void Mul__4AMtxRC4AMtxT1();
extern void Mul__5AVec3RC4AMtx();

void Initialize__21ApePointMassBonePointb(struct ApePointMassBonePoint *self, int flag)
{
    struct AMtx tmp;

    Mul__4AMtxRC4AMtxT1(&tmp, self->link_b->mtx, self->link_a + 0x10);
    self->prev = self->cur;
    self->cur = self->ext;
    Mul__5AVec3RC4AMtx((struct AVec3 *)&self->cur, &tmp);
    if (flag) {
        self->prev = self->cur;
        self->rest = _10AVec3Const$ZERO;
    }
}
