/* inflateSync -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Skips damaged input up to the next full flush point.
 *
 * Follows zlib 1.2.3 inflate.c, Copyright (C) 1995-2005 Mark Adler (zlib licence).
 */

typedef unsigned char Byte;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef void *voidpf;

typedef voidpf (*alloc_func)(voidpf opaque, uInt items, uInt size);
typedef void (*free_func)(voidpf opaque, voidpf address);

#define Z_NULL 0
#define Z_OK 0
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR (-3)
#define Z_MEM_ERROR (-4)
#define Z_BUF_ERROR (-5)
#define Z_VERSION_ERROR (-6)

typedef struct code {
    unsigned char op;
    unsigned char bits;
    unsigned short val;
} code;

typedef enum {
    HEAD, FLAGS, TIME, OS, EXLEN, EXTRA, NAME, COMMENT, HCRC,
    DICTID, DICT,
    TYPE, TYPEDO, STORED, COPY, TABLE, LENLENS, CODELENS,
    LEN, LENEXT, DIST, DISTEXT, MATCH, LIT,
    CHECK, LENGTH, DONE, BAD, MEM, SYNC
} inflate_mode;

struct inflate_state {
    inflate_mode mode;          /* 0x00 */
    int last;                   /* 0x04 */
    int wrap;                   /* 0x08 */
    int havedict;               /* 0x0C */
    int flags;                  /* 0x10 */
    unsigned dmax;              /* 0x14 */
    unsigned long check;        /* 0x18 */
    unsigned long total;        /* 0x20 */
    void *head;                 /* 0x28 */
    unsigned wbits;             /* 0x2C */
    unsigned wsize;             /* 0x30 */
    unsigned whave;             /* 0x34 */
    unsigned write;             /* 0x38 */
    unsigned char *window;      /* 0x3C */
    unsigned long hold;         /* 0x40 */
    unsigned bits;              /* 0x48 */
    unsigned length;            /* 0x4C */
    unsigned offset;            /* 0x50 */
    unsigned extra;             /* 0x54 */
    code const *lencode;        /* 0x58 */
    code const *distcode;       /* 0x5C */
    unsigned lenbits;           /* 0x60 */
    unsigned distbits;          /* 0x64 */
    unsigned ncode;             /* 0x68 */
    unsigned nlen;              /* 0x6C */
    unsigned ndist;             /* 0x70 */
    unsigned have;              /* 0x74 */
    code *next;                 /* 0x78 */
    unsigned short lens[320];   /* 0x7C */
    unsigned short work[288];   /* 0x2FC */
    code codes[2048];           /* 0x53C */
};

typedef struct z_stream_s {
    Byte *next_in;              /* 0x00 */
    uInt avail_in;              /* 0x04 */
    uLong total_in;             /* 0x08 */
    Byte *next_out;             /* 0x10 */
    uInt avail_out;             /* 0x14 */
    uLong total_out;            /* 0x18 */
    char *msg;                  /* 0x20 */
    struct internal_state *state; /* 0x24 */
    alloc_func zalloc;          /* 0x28 */
    free_func zfree;            /* 0x2C */
    voidpf opaque;              /* 0x30 */
    int data_type;              /* 0x34 */
    uLong adler;                /* 0x38 */
    uLong reserved;             /* 0x40 */
} z_stream;

typedef z_stream *z_streamp;

extern unsigned func_FE_0C4A80(unsigned *have, unsigned char *buf, unsigned len);
extern int inflateReset(z_streamp strm);

int inflateSync(z_streamp strm)
{
    unsigned len;               /* number of bytes to look at or looked at */
    unsigned long in, out;      /* temporary to save total_in and total_out */
    unsigned char buf[4];       /* to restore bit buffer to byte string */
    struct inflate_state *state;

    /* check parameters */
    if (strm == Z_NULL || strm->state == Z_NULL) return Z_STREAM_ERROR;
    state = (struct inflate_state *)strm->state;
    if (strm->avail_in == 0 && state->bits < 8) return Z_BUF_ERROR;

    /* if first time, start search in bit buffer */
    if (state->mode != SYNC) {
        state->mode = SYNC;
        state->hold <<= state->bits & 7;
        state->bits -= state->bits & 7;
        len = 0;
        while (state->bits >= 8) {
            buf[len++] = (unsigned char)(state->hold);
            state->hold >>= 8;
            state->bits -= 8;
        }
        state->have = 0;
        func_FE_0C4A80(&(state->have), buf, len);
    }

    /* search available input */
    len = func_FE_0C4A80(&(state->have), strm->next_in, strm->avail_in);
    strm->avail_in -= len;
    strm->next_in += len;
    strm->total_in += len;

    /* return no joy or set up to restart inflate() on a new block */
    if (state->have != 4) return Z_DATA_ERROR;
    in = strm->total_in;  out = strm->total_out;
    inflateReset(strm);
    strm->total_in = in;  strm->total_out = out;
    state->mode = TYPE;
    return Z_OK;
}
