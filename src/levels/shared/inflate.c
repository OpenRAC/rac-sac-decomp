/* inflate -- 6628 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The inflate() of the zlib 1.2.3 library: decompresses as much of the input
 * as the input and output space allow, one state of the stream at a time.
 *
 * Follows zlib 1.2.3 inflate.c, Copyright (C) 1995-2005 Mark Adler (zlib licence).
 */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;

/* One entry of a decoding table. */
typedef struct code {
    u8 op;   /* 0x0: operation, extra bits or table bits */
    u8 bits; /* 0x1: bits in this part of the code */
    u16 val; /* 0x2: offset in table or code value */
} code;

typedef struct gz_header {
    int text;      /* 0x00 */
    u64 time;      /* 0x08 */
    int xflags;    /* 0x10 */
    int os;        /* 0x14 */
    u8 *extra;     /* 0x18 */
    u32 extra_len; /* 0x1C */
    u32 extra_max; /* 0x20 */
    u8 *name;      /* 0x24 */
    u32 name_max;  /* 0x28 */
    u8 *comment;   /* 0x2C */
    u32 comm_max;  /* 0x30 */
    int hcrc;      /* 0x34 */
    int done;      /* 0x38 */
} gz_header;

typedef enum inflate_mode {
    HEAD,
    FLAGS,
    TIME,
    OS,
    EXLEN,
    EXTRA,
    NAME,
    COMMENT,
    HCRC,
    DICTID,
    DICT,
    TYPE,
    TYPEDO,
    STORED,
    COPY,
    TABLE,
    LENLENS,
    CODELENS,
    LEN,
    LENEXT,
    DIST,
    DISTEXT,
    MATCH,
    LIT,
    CHECK,
    LENGTH,
    DONE,
    BAD,
    MEM,
    SYNC
} inflate_mode;

typedef struct inflate_state {
    inflate_mode mode;    /* 0x000 */
    int last;             /* 0x004 */
    int wrap;             /* 0x008 */
    int havedict;         /* 0x00C */
    int flags;            /* 0x010 */
    u32 dmax;             /* 0x014 */
    u64 check;            /* 0x018 */
    u64 total;            /* 0x020 */
    gz_header *head;      /* 0x028 */
    u32 wbits;            /* 0x02C */
    u32 wsize;            /* 0x030 */
    u32 whave;            /* 0x034 */
    u32 write;            /* 0x038 */
    u8 *window;           /* 0x03C */
    u64 hold;             /* 0x040 */
    u32 bits;             /* 0x048 */
    u32 length;           /* 0x04C */
    u32 offset;           /* 0x050 */
    u32 extra;            /* 0x054 */
    const code *lencode;  /* 0x058 */
    const code *distcode; /* 0x05C */
    u32 lenbits;          /* 0x060 */
    u32 distbits;         /* 0x064 */
    u32 ncode;            /* 0x068 */
    u32 nlen;             /* 0x06C */
    u32 ndist;            /* 0x070 */
    u32 have;             /* 0x074 */
    code *next;           /* 0x078 */
    u16 lens[320];        /* 0x07C */
    u16 work[288];        /* 0x2FC */
    code codes[2048];     /* 0x53C */
} inflate_state;

typedef struct z_stream {
    u8 *next_in;          /* 0x00 */
    u32 avail_in;         /* 0x04 */
    u64 total_in;         /* 0x08 */
    u8 *next_out;         /* 0x10 */
    u32 avail_out;        /* 0x14 */
    u64 total_out;        /* 0x18 */
    const char *msg;      /* 0x20 */
    inflate_state *state; /* 0x24 */
    void *zalloc;         /* 0x28 */
    void *zfree;          /* 0x2C */
    void *opaque;         /* 0x30 */
    int data_type;        /* 0x34 */
    u64 adler;            /* 0x38 */
    u64 reserved;         /* 0x40 */
} z_stream;

typedef enum codetype {
    CODES,
    LENS,
    DISTS
} codetype;

#define Z_FINISH 4
#define Z_BLOCK 5

#define Z_OK 0
#define Z_STREAM_END 1
#define Z_NEED_DICT 2
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR (-3)
#define Z_MEM_ERROR (-4)
#define Z_BUF_ERROR (-5)

#define Z_DEFLATED 8

extern void *memcpy(void *dst, const void *src, u32 size);
extern u64 crc32(u64 crc, const u8 *buf, u32 len);
extern u64 adler32(u64 adler, const u8 *buf, u32 len);
extern int inflate_table(codetype type, u16 *lens, u32 codes, code **table, u32 *bits, u16 *work);
extern void inflate_fast(z_stream *strm, u32 start);
extern void func_FE_0C2D48(inflate_state *state);         /* selects the fixed code tables */
extern int func_FE_0C2D78(z_stream *strm, u32 out);       /* updates the sliding window */

extern const u16 D_FE_0013D7D0[19]; /* permutation of code lengths */
extern const char D_FE_0013D7F8[];  /* "incorrect header check" */
extern const char D_FE_0013D810[];  /* "unknown compression method" */
extern const char D_FE_0013D830[];  /* "invalid window size" */
extern const char D_FE_0013D848[];  /* "unknown header flags set" */
extern const char D_FE_0013D868[];  /* "header crc mismatch" */
extern const char D_FE_0013D880[];  /* "invalid block type" */
extern const char D_FE_0013D898[];  /* "invalid stored block lengths" */
extern const char D_FE_0013D8B8[];  /* "too many length or distance symbols" */
extern const char D_FE_0013D8E0[];  /* "invalid code lengths set" */
extern const char D_FE_0013D900[];  /* "invalid bit length repeat" */
extern const char D_FE_0013D920[];  /* "invalid literal/lengths set" */
extern const char D_FE_0013D940[];  /* "invalid distances set" */
extern const char D_FE_0013D958[];  /* "invalid literal/length code" */
extern const char D_FE_0013D978[];  /* "invalid distance code" */
extern const char D_FE_0013D990[];  /* "invalid distance too far back" */
extern const char D_FE_0013D9B0[];  /* "incorrect data check" */
extern const char D_FE_0013D9C8[];  /* "incorrect length check" */

#define UPDATE(check, buf, len) \
    (state->flags ? crc32(check, buf, len) : adler32(check, buf, len))

/* Check macros for the gzip header. */
#define CRC2(check, word) \
    do { \
        hbuf[0] = (u8)(word); \
        hbuf[1] = (u8)((word) >> 8); \
        check = crc32(check, hbuf, 2); \
    } while (0)

#define CRC4(check, word) \
    do { \
        hbuf[0] = (u8)(word); \
        hbuf[1] = (u8)((word) >> 8); \
        hbuf[2] = (u8)((word) >> 16); \
        hbuf[3] = (u8)((word) >> 24); \
        check = crc32(check, hbuf, 4); \
    } while (0)

/* Load registers with state for speed. */
#define LOAD() \
    do { \
        put = strm->next_out; \
        left = strm->avail_out; \
        next = strm->next_in; \
        have = strm->avail_in; \
        hold = state->hold; \
        bits = state->bits; \
    } while (0)

/* Restore state from registers. */
#define RESTORE() \
    do { \
        strm->next_out = put; \
        strm->avail_out = left; \
        strm->next_in = next; \
        strm->avail_in = have; \
        state->hold = hold; \
        state->bits = bits; \
    } while (0)

/* Clear the input bit accumulator. */
#define INITBITS() \
    do { \
        hold = 0; \
        bits = 0; \
    } while (0)

/* Get a byte of input into the bit accumulator, or leave if there is none. */
#define PULLBYTE() \
    do { \
        if (have == 0) goto inf_leave; \
        have--; \
        hold += (u64)(*next++) << bits; \
        bits += 8; \
    } while (0)

/* Assure that there are at least n bits in the bit accumulator. */
#define NEEDBITS(n) \
    do { \
        while (bits < (u32)(n)) \
            PULLBYTE(); \
    } while (0)

/* Return the low n bits of the bit accumulator. */
#define BITS(n) \
    ((u32)hold & ((1U << (n)) - 1))

/* Remove n bits from the bit accumulator. */
#define DROPBITS(n) \
    do { \
        hold >>= (n); \
        bits -= (u32)(n); \
    } while (0)

/* Remove zero to seven bits as needed to go to a byte boundary. */
#define BYTEBITS() \
    do { \
        hold >>= bits & 7; \
        bits -= bits & 7; \
    } while (0)

/* Reverse the bytes in a 32-bit value. */
#define REVERSE(q) \
    ((((q) >> 24) & 0xff) + (((q) >> 8) & 0xff00) + \
     (((q) & 0xff00) << 8) + (((q) & 0xff) << 24))

int inflate(z_stream *strm, int flush)
{
    inflate_state *state;
    u8 *next;    /* next input */
    u8 *put;     /* next output */
    u32 have;    /* available input */
    u32 left;    /* available output */
    u64 hold;    /* bit buffer */
    u32 bits;    /* bits in bit buffer */
    u32 in;      /* starting available input */
    u32 out;     /* starting available output */
    u32 copy;    /* number of stored or match bytes to copy */
    u8 *from;    /* where to copy match bytes from */
    code this;   /* current decoding table entry */
    code last;   /* parent table entry */
    u32 len;     /* length to copy for repeats, bits to drop */
    int ret;     /* return code */
    u8 hbuf[4];  /* buffer for gzip header crc calculation */

    if (strm == 0 || strm->state == 0 || strm->next_out == 0 ||
        (strm->next_in == 0 && strm->avail_in != 0))
        return Z_STREAM_ERROR;

    state = strm->state;
    if (state->mode == TYPE) state->mode = TYPEDO; /* skip check */
    LOAD();
    in = have;
    out = left;
    ret = Z_OK;
    for (;;)
        switch (state->mode) {
        case HEAD:
            if (state->wrap == 0) {
                state->mode = TYPEDO;
                break;
            }
            NEEDBITS(16);
            if ((state->wrap & 2) && hold == 0x8b1f) { /* gzip header */
                state->check = crc32(0, 0, 0);
                CRC2(state->check, hold);
                INITBITS();
                state->mode = FLAGS;
                break;
            }
            state->flags = 0; /* expect zlib header */
            if (state->head != 0)
                state->head->done = -1;
            if (!(state->wrap & 1) || /* check if zlib header allowed */
                ((BITS(8) << 8) + (hold >> 8)) % 31) {
                strm->msg = D_FE_0013D7F8;
                state->mode = BAD;
                break;
            }
            if (BITS(4) != Z_DEFLATED) {
                strm->msg = D_FE_0013D810;
                state->mode = BAD;
                break;
            }
            DROPBITS(4);
            len = BITS(4) + 8;
            if (len > state->wbits) {
                strm->msg = D_FE_0013D830;
                state->mode = BAD;
                break;
            }
            state->dmax = 1U << len;
            strm->adler = state->check = adler32(0, 0, 0);
            state->mode = hold & 0x200 ? DICTID : TYPE;
            INITBITS();
            break;
        case FLAGS:
            NEEDBITS(16);
            state->flags = (int)(hold);
            if ((state->flags & 0xff) != Z_DEFLATED) {
                strm->msg = D_FE_0013D810;
                state->mode = BAD;
                break;
            }
            if (state->flags & 0xe000) {
                strm->msg = D_FE_0013D848;
                state->mode = BAD;
                break;
            }
            if (state->head != 0)
                state->head->text = (int)((hold >> 8) & 1);
            if (state->flags & 0x0200) CRC2(state->check, hold);
            INITBITS();
            state->mode = TIME;
        case TIME:
            NEEDBITS(32);
            if (state->head != 0)
                state->head->time = hold;
            if (state->flags & 0x0200) CRC4(state->check, hold);
            INITBITS();
            state->mode = OS;
        case OS:
            NEEDBITS(16);
            if (state->head != 0) {
                state->head->xflags = (int)(hold & 0xff);
                state->head->os = (int)(hold >> 8);
            }
            if (state->flags & 0x0200) CRC2(state->check, hold);
            INITBITS();
            state->mode = EXLEN;
        case EXLEN:
            if (state->flags & 0x0400) {
                NEEDBITS(16);
                state->length = (u32)(hold);
                if (state->head != 0)
                    state->head->extra_len = (u32)hold;
                if (state->flags & 0x0200) CRC2(state->check, hold);
                INITBITS();
            }
            else if (state->head != 0)
                state->head->extra = 0;
            state->mode = EXTRA;
        case EXTRA:
            if (state->flags & 0x0400) {
                copy = state->length;
                if (copy > have) copy = have;
                if (copy) {
                    if (state->head != 0 &&
                        state->head->extra != 0) {
                        len = state->head->extra_len - state->length;
                        memcpy(state->head->extra + len, next,
                               len + copy > state->head->extra_max ?
                               state->head->extra_max - len : copy);
                    }
                    if (state->flags & 0x0200)
                        state->check = crc32(state->check, next, copy);
                    have -= copy;
                    next += copy;
                    state->length -= copy;
                }
                if (state->length) goto inf_leave;
            }
            state->length = 0;
            state->mode = NAME;
        case NAME:
            if (state->flags & 0x0800) {
                if (have == 0) goto inf_leave;
                copy = 0;
                do {
                    len = (u32)(next[copy++]);
                    if (state->head != 0 &&
                        state->head->name != 0 &&
                        state->length < state->head->name_max)
                        state->head->name[state->length++] = len;
                } while (len && copy < have);
                if (state->flags & 0x0200)
                    state->check = crc32(state->check, next, copy);
                have -= copy;
                next += copy;
                if (len) goto inf_leave;
            }
            else if (state->head != 0)
                state->head->name = 0;
            state->length = 0;
            state->mode = COMMENT;
        case COMMENT:
            if (state->flags & 0x1000) {
                if (have == 0) goto inf_leave;
                copy = 0;
                do {
                    len = (u32)(next[copy++]);
                    if (state->head != 0 &&
                        state->head->comment != 0 &&
                        state->length < state->head->comm_max)
                        state->head->comment[state->length++] = len;
                } while (len && copy < have);
                if (state->flags & 0x0200)
                    state->check = crc32(state->check, next, copy);
                have -= copy;
                next += copy;
                if (len) goto inf_leave;
            }
            else if (state->head != 0)
                state->head->comment = 0;
            state->mode = HCRC;
        case HCRC:
            if (state->flags & 0x0200) {
                NEEDBITS(16);
                if (hold != (state->check & 0xffff)) {
                    strm->msg = D_FE_0013D868;
                    state->mode = BAD;
                    break;
                }
                INITBITS();
            }
            if (state->head != 0) {
                state->head->hcrc = (int)((state->flags >> 9) & 1);
                state->head->done = 1;
            }
            strm->adler = state->check = crc32(0, 0, 0);
            state->mode = TYPE;
            break;
        case DICTID:
            NEEDBITS(32);
            strm->adler = state->check = REVERSE(hold);
            INITBITS();
            state->mode = DICT;
        case DICT:
            if (state->havedict == 0) {
                RESTORE();
                return Z_NEED_DICT;
            }
            strm->adler = state->check = adler32(0, 0, 0);
            state->mode = TYPE;
        case TYPE:
            if (flush == Z_BLOCK) goto inf_leave;
        case TYPEDO:
            if (state->last) {
                BYTEBITS();
                state->mode = CHECK;
                break;
            }
            NEEDBITS(3);
            state->last = BITS(1);
            DROPBITS(1);
            switch (BITS(2)) {
            case 0: /* stored block */
                state->mode = STORED;
                break;
            case 1: /* fixed block */
                func_FE_0C2D48(state);
                state->mode = LEN; /* decode codes */
                break;
            case 2: /* dynamic block */
                state->mode = TABLE;
                break;
            case 3:
                strm->msg = D_FE_0013D880;
                state->mode = BAD;
            }
            DROPBITS(2);
            break;
        case STORED:
            BYTEBITS(); /* go to byte boundary */
            NEEDBITS(32);
            if ((hold & 0xffff) != ((hold >> 16) ^ 0xffff)) {
                strm->msg = D_FE_0013D898;
                state->mode = BAD;
                break;
            }
            state->length = (u32)hold & 0xffff;
            INITBITS();
            state->mode = COPY;
        case COPY:
            copy = state->length;
            if (copy) {
                if (copy > have) copy = have;
                if (copy > left) copy = left;
                if (copy == 0) goto inf_leave;
                memcpy(put, next, copy);
                have -= copy;
                next += copy;
                left -= copy;
                put += copy;
                state->length -= copy;
                break;
            }
            state->mode = TYPE;
            break;
        case TABLE:
            NEEDBITS(14);
            state->nlen = BITS(5) + 257;
            DROPBITS(5);
            state->ndist = BITS(5) + 1;
            DROPBITS(5);
            state->ncode = BITS(4) + 4;
            DROPBITS(4);
            if (state->nlen > 286 || state->ndist > 30) {
                strm->msg = D_FE_0013D8B8;
                state->mode = BAD;
                break;
            }
            state->have = 0;
            state->mode = LENLENS;
        case LENLENS:
            while (state->have < state->ncode) {
                NEEDBITS(3);
                state->lens[D_FE_0013D7D0[state->have++]] = (u16)BITS(3);
                DROPBITS(3);
            }
            while (state->have < 19)
                state->lens[D_FE_0013D7D0[state->have++]] = 0;
            state->next = state->codes;
            state->lencode = (const code *)(state->next);
            state->lenbits = 7;
            ret = inflate_table(CODES, state->lens, 19, &(state->next),
                                &(state->lenbits), state->work);
            if (ret) {
                strm->msg = D_FE_0013D8E0;
                state->mode = BAD;
                break;
            }
            state->have = 0;
            state->mode = CODELENS;
        case CODELENS:
            while (state->have < state->nlen + state->ndist) {
                for (;;) {
                    this = state->lencode[BITS(state->lenbits)];
                    if ((u32)(this.bits) <= bits) break;
                    PULLBYTE();
                }
                if (this.val < 16) {
                    NEEDBITS(this.bits);
                    DROPBITS(this.bits);
                    state->lens[state->have++] = this.val;
                }
                else {
                    if (this.val == 16) {
                        NEEDBITS(this.bits + 2);
                        DROPBITS(this.bits);
                        if (state->have == 0) {
                            strm->msg = D_FE_0013D900;
                            state->mode = BAD;
                            break;
                        }
                        len = state->lens[state->have - 1];
                        copy = 3 + BITS(2);
                        DROPBITS(2);
                    }
                    else if (this.val == 17) {
                        NEEDBITS(this.bits + 3);
                        DROPBITS(this.bits);
                        len = 0;
                        copy = 3 + BITS(3);
                        DROPBITS(3);
                    }
                    else {
                        NEEDBITS(this.bits + 7);
                        DROPBITS(this.bits);
                        len = 0;
                        copy = 11 + BITS(7);
                        DROPBITS(7);
                    }
                    if (state->have + copy > state->nlen + state->ndist) {
                        strm->msg = D_FE_0013D900;
                        state->mode = BAD;
                        break;
                    }
                    while (copy--)
                        state->lens[state->have++] = (u16)len;
                }
            }

            /* handle error breaks in while */
            if (state->mode == BAD) break;

            /* build code tables */
            state->next = state->codes;
            state->lencode = (const code *)(state->next);
            state->lenbits = 9;
            ret = inflate_table(LENS, state->lens, state->nlen, &(state->next),
                                &(state->lenbits), state->work);
            if (ret) {
                strm->msg = D_FE_0013D920;
                state->mode = BAD;
                break;
            }
            state->distcode = (const code *)(state->next);
            state->distbits = 6;
            ret = inflate_table(DISTS, state->lens + state->nlen, state->ndist,
                                &(state->next), &(state->distbits), state->work);
            if (ret) {
                strm->msg = D_FE_0013D940;
                state->mode = BAD;
                break;
            }
            state->mode = LEN;
        case LEN:
            if (have >= 6 && left >= 258) {
                RESTORE();
                inflate_fast(strm, out);
                LOAD();
                break;
            }
            for (;;) {
                this = state->lencode[BITS(state->lenbits)];
                if ((u32)(this.bits) <= bits) break;
                PULLBYTE();
            }
            if (this.op && (this.op & 0xf0) == 0) {
                last = this;
                for (;;) {
                    this = state->lencode[last.val +
                            (BITS(last.bits + last.op) >> last.bits)];
                    if ((u32)(last.bits + this.bits) <= bits) break;
                    PULLBYTE();
                }
                DROPBITS(last.bits);
            }
            DROPBITS(this.bits);
            state->length = (u32)this.val;
            if ((int)(this.op) == 0) {
                state->mode = LIT;
                break;
            }
            if (this.op & 32) {
                state->mode = TYPE;
                break;
            }
            if (this.op & 64) {
                strm->msg = D_FE_0013D958;
                state->mode = BAD;
                break;
            }
            state->extra = (u32)(this.op) & 15;
            state->mode = LENEXT;
        case LENEXT:
            if (state->extra) {
                NEEDBITS(state->extra);
                state->length += BITS(state->extra);
                DROPBITS(state->extra);
            }
            state->mode = DIST;
        case DIST:
            for (;;) {
                this = state->distcode[BITS(state->distbits)];
                if ((u32)(this.bits) <= bits) break;
                PULLBYTE();
            }
            if ((this.op & 0xf0) == 0) {
                last = this;
                for (;;) {
                    this = state->distcode[last.val +
                            (BITS(last.bits + last.op) >> last.bits)];
                    if ((u32)(last.bits + this.bits) <= bits) break;
                    PULLBYTE();
                }
                DROPBITS(last.bits);
            }
            DROPBITS(this.bits);
            if (this.op & 64) {
                strm->msg = D_FE_0013D978;
                state->mode = BAD;
                break;
            }
            state->offset = (u32)this.val;
            state->extra = (u32)(this.op) & 15;
            state->mode = DISTEXT;
        case DISTEXT:
            if (state->extra) {
                NEEDBITS(state->extra);
                state->offset += BITS(state->extra);
                DROPBITS(state->extra);
            }
            if (state->offset > state->whave + out - left) {
                strm->msg = D_FE_0013D990;
                state->mode = BAD;
                break;
            }
            state->mode = MATCH;
        case MATCH:
            if (left == 0) goto inf_leave;
            copy = out - left;
            if (state->offset > copy) { /* copy from window */
                copy = state->offset - copy;
                if (copy > state->write) {
                    copy -= state->write;
                    from = state->window + (state->wsize - copy);
                }
                else
                    from = state->window + (state->write - copy);
                if (copy > state->length) copy = state->length;
            }
            else { /* copy from output */
                from = put - state->offset;
                copy = state->length;
            }
            if (copy > left) copy = left;
            left -= copy;
            state->length -= copy;
            do {
                *put++ = *from++;
            } while (--copy);
            if (state->length == 0) state->mode = LEN;
            break;
        case LIT:
            if (left == 0) goto inf_leave;
            *put++ = (u8)(state->length);
            left--;
            state->mode = LEN;
            break;
        case CHECK:
            if (state->wrap) {
                NEEDBITS(32);
                out -= left;
                strm->total_out += out;
                state->total += out;
                if (out)
                    strm->adler = state->check =
                        UPDATE(state->check, put - out, out);
                out = left;
                if ((state->flags ? hold : REVERSE(hold)) != state->check) {
                    strm->msg = D_FE_0013D9B0;
                    state->mode = BAD;
                    break;
                }
                INITBITS();
            }
            state->mode = LENGTH;
        case LENGTH:
            if (state->wrap && state->flags) {
                NEEDBITS(32);
                if (hold != (state->total & 0xffffffffUL)) {
                    strm->msg = D_FE_0013D9C8;
                    state->mode = BAD;
                    break;
                }
                INITBITS();
            }
            state->mode = DONE;
        case DONE:
            ret = Z_STREAM_END;
            goto inf_leave;
        case BAD:
            ret = Z_DATA_ERROR;
            goto inf_leave;
        case MEM:
            return Z_MEM_ERROR;
        case SYNC:
        default:
            return Z_STREAM_ERROR;
        }

    /*
     * Return from inflate(), updating the total counts and the check value.
     * If there was no progress during the inflate() call, return a buffer
     * error.
     */
inf_leave:
    RESTORE();
    if (state->wsize || (state->mode < CHECK && out != strm->avail_out))
        if (func_FE_0C2D78(strm, out)) {
            state->mode = MEM;
            return Z_MEM_ERROR;
        }
    in -= strm->avail_in;
    out -= strm->avail_out;
    strm->total_in += in;
    strm->total_out += out;
    state->total += out;
    if (state->wrap && out)
        strm->adler = state->check =
            UPDATE(state->check, strm->next_out - out, out);
    strm->data_type = state->bits + (state->last ? 64 : 0) +
                      (state->mode == TYPE ? 128 : 0);
    if (((in == 0 && out == 0) || flush == Z_FINISH) && ret == Z_OK)
        ret = Z_BUF_ERROR;
    return ret;
}
