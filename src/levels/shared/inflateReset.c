/* inflateReset -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * zlib 1.2.x inflate.c: resets a stream's decompression state so a new
 * stream can be inflated without reallocating it.
 */

typedef unsigned char Byte;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef void *voidpf;

#define Z_NULL 0
#define Z_OK 0
#define Z_STREAM_ERROR (-2)

typedef struct code {
    unsigned char op;
    unsigned char bits;
    unsigned short val;
} code;

typedef enum {
    HEAD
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
    voidpf zalloc;              /* 0x28 */
    voidpf zfree;               /* 0x2C */
    voidpf opaque;              /* 0x30 */
    int data_type;              /* 0x34 */
    uLong adler;                /* 0x38 */
    uLong reserved;             /* 0x40 */
} z_stream;

typedef z_stream *z_streamp;

int inflateReset(z_streamp strm)
{
    struct inflate_state *state;

    if (strm == Z_NULL || strm->state == Z_NULL) return Z_STREAM_ERROR;
    state = (struct inflate_state *)strm->state;
    strm->total_in = strm->total_out = state->total = 0;
    strm->msg = Z_NULL;
    strm->adler = 1;        /* to support ill-conceived Java test suite */
    state->mode = HEAD;
    state->last = 0;
    state->havedict = 0;
    state->dmax = 32768U;
    state->head = Z_NULL;
    state->wsize = 0;
    state->whave = 0;
    state->write = 0;
    state->hold = 0;
    state->bits = 0;
    state->lencode = state->distcode = state->next = state->codes;
    return Z_OK;
}
