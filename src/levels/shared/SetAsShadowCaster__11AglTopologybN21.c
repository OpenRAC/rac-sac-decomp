/* SetAsShadowCaster__11AglTopologybN21 -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores three flag bits (16, 17 and 18) into the 64-bit flag word of the
 * topology, one bit per argument.
 */

struct AglTopology {
    unsigned char pad00[0x110];
    unsigned long long flags;   /* 0x110 */
};

void SetAsShadowCaster__11AglTopologybN21(struct AglTopology *self, unsigned char a, unsigned char b, unsigned char c)
{
    unsigned long long bits;

    bits = self->flags;
    bits &= ~0x10000ULL;
    bits |= (unsigned long long)(a & 1) << 16;
    bits &= ~0x20000ULL;
    bits |= (unsigned long long)(b & 1) << 17;
    bits &= ~0x40000ULL;
    bits |= (unsigned long long)(c & 1) << 18;
    self->flags = bits;
}
