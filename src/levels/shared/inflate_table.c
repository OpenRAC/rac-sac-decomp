/* inflate_table -- 1464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * zlib 1.2.x inftrees.c: builds the lookup tables that decode a set of code lengths, a root table of the wanted
 * width followed by the tables of the longer codes. Returns 0 on success, -1 for a wrong set of lengths, and 1 when
 * the tables would need more room than there is.
 *
 * Follows zlib 1.2.3 inftrees.c, Copyright (C) 1995-2005 Mark Adler (zlib licence).
 */

typedef struct code {
    unsigned char op;
    unsigned char bits;
    unsigned short val;
} code;

typedef enum { CODES, LENS, DISTS } codetype;
extern const unsigned short D_FE_0013DA90[31];
extern const unsigned short D_FE_0013DAD0[31];
extern const unsigned short D_FE_0013DB10[32];
extern const unsigned short D_FE_0013DB50[32];

int inflate_table(codetype type, unsigned short *lens, unsigned codes, code **table, unsigned *bits, unsigned short *work)
{
    unsigned len;               /* the length of the current code */
    unsigned sym;               /* the current symbol */
    unsigned min, max;          /* the shortest and the longest code */
    unsigned root;              /* index bits of the root table */
    unsigned curr;              /* index bits of the current table */
    unsigned drop;              /* bits already used by the root table */
    int left;                   /* codes still free */
    unsigned used;              /* entries in use */
    unsigned huff;              /* the code, bits reversed */
    unsigned incr;              /* step of the code */
    unsigned fill;              /* step of the filled entries */
    unsigned low;               /* low bits of the current root entry */
    unsigned mask;              /* mask of those low bits */
    code this;
    code *next;                 /* the next free place */
    const unsigned short *base; /* base values */
    const unsigned short *extra; /* extra bits */
    int end;                    /* use base and extra for symbols above this */
    unsigned short count[15 + 1];
    unsigned short offs[15 + 1];

    for (len = 0; len <= 15; len++)
        count[len] = 0;
    for (sym = 0; sym < codes; sym++)
        count[lens[sym]]++;

    root = *bits;
    for (max = 15; max >= 1; max--)
        if (count[max] != 0)
            break;
    if (root > max)
        root = max;
    if (max == 0) {
        this.op = 64;
        this.bits = 1;
        this.val = 0;
        *(*table)++ = this;
        *(*table)++ = this;
        *bits = 1;
        return 0;
    }
    for (min = 1; min <= 15; min++)
        if (count[min] != 0)
            break;
    if (root < min)
        root = min;

    left = 1;
    for (len = 1; len <= 15; len++) {
        left <<= 1;
        left -= count[len];
        if (left < 0)
            return -1;
    }
    if (left > 0 && (type == CODES || max != 1))
        return -1;

    offs[1] = 0;
    for (len = 1; len < 15; len++)
        offs[len + 1] = offs[len] + count[len];

    for (sym = 0; sym < codes; sym++)
        if (lens[sym] != 0)
            work[offs[lens[sym]]++] = (unsigned short)sym;

    switch (type) {
    case CODES:
        base = extra = work;
        end = 19;
        break;
    case LENS:
        base = D_FE_0013DA90;
        base -= 257;
        extra = D_FE_0013DAD0;
        extra -= 257;
        end = 256;
        break;
    default:
        base = D_FE_0013DB10;
        extra = D_FE_0013DB50;
        end = -1;
    }

    huff = 0;
    sym = 0;
    len = min;
    next = *table;
    curr = root;
    drop = 0;
    low = (unsigned)(-1);
    used = 1U << root;
    mask = used - 1;

    if (type == LENS && used >= 2048 - 592)
        return 1;

    while (1) {
        this.bits = (unsigned char)(len - drop);
        if ((int)(work[sym]) < end) {
            this.op = (unsigned char)0;
            this.val = work[sym];
        } else if ((int)(work[sym]) > end) {
            this.op = (unsigned char)(extra[work[sym]]);
            this.val = base[work[sym]];
        } else {
            this.op = (unsigned char)(32 + 64);
            this.val = 0;
        }

        incr = 1U << (len - drop);
        fill = 1U << curr;
        min = fill;
        do {
            fill -= incr;
            next[(huff >> drop) + fill] = this;
        } while (fill != 0);

        incr = 1U << (len - 1);
        while (huff & incr)
            incr >>= 1;
        if (incr != 0) {
            huff &= incr - 1;
            huff += incr;
        } else
            huff = 0;

        sym++;
        if (--(count[len]) == 0) {
            if (len == max)
                break;
            len = lens[work[sym]];
        }

        if (len > root && (huff & mask) != low) {
            if (drop == 0)
                drop = root;
            next += min;

            curr = len - drop;
            left = (int)(1 << curr);
            while (curr + drop < max) {
                left -= count[curr + drop];
                if (left <= 0)
                    break;
                curr++;
                left <<= 1;
            }

            used += 1U << curr;
            if (type == LENS && used >= 2048 - 592)
                return 1;

            low = huff & mask;
            (*table)[low].op = (unsigned char)curr;
            (*table)[low].bits = (unsigned char)root;
            (*table)[low].val = (unsigned short)(next - *table);
        }
    }

    this.op = (unsigned char)64;
    this.bits = (unsigned char)(len - drop);
    this.val = (unsigned short)0;
    while (huff != 0) {
        if (drop != 0 && (huff & mask) != low) {
            drop = 0;
            len = root;
            next = *table;
            curr = root;
            this.bits = (unsigned char)len;
        }
        next[huff >> drop] = this;

        incr = 1U << (len - 1);
        while (huff & incr)
            incr >>= 1;
        if (incr != 0) {
            huff &= incr - 1;
            huff += incr;
        } else
            huff = 0;
    }

    *table += used;
    *bits = root;
    return 0;
}
