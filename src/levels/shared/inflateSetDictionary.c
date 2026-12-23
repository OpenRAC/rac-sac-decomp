/* inflateSetDictionary -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads a preset dictionary into the window of an inflate stream.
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

extern void *memcpy(void *dst, const void *src, unsigned int size);
extern unsigned long adler32(unsigned long adler, const Byte *buf, uInt len);
extern int func_FE_0C2D78(z_streamp strm, unsigned out);

int inflateSetDictionary(z_streamp strm, const Byte *dictionary, uInt dictLength)
{
    struct inflate_state *state;
    unsigned long id;

    /* check state */
    if (strm == Z_NULL || strm->state == Z_NULL) return Z_STREAM_ERROR;
    state = (struct inflate_state *)strm->state;
    if (state->wrap != 0 && state->mode != DICT)
        return Z_STREAM_ERROR;

    /* check for correct dictionary id */
    if (state->mode == DICT) {
        id = adler32(0L, Z_NULL, 0);
        id = adler32(id, dictionary, dictLength);
        if (id != state->check)
            return Z_DATA_ERROR;
    }

    /* copy dictionary to window */
    if (func_FE_0C2D78(strm, strm->avail_out)) {
        state->mode = MEM;
        return Z_MEM_ERROR;
    }
    if (dictLength > state->wsize) {
        memcpy(state->window, dictionary + dictLength - state->wsize,
               state->wsize);
        state->whave = state->wsize;
    }
    else {
        memcpy(state->window + state->wsize - dictLength, dictionary,
               dictLength);
        state->whave = dictLength;
    }
    state->havedict = 1;
    return Z_OK;
}
