/* Open__8AglMoviePCcUi -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a movie and opens its file and its frame buffer.  Returns null when
 * the player, the file or the buffer is not available.
 */

typedef struct Bink {
    unsigned int width;         /* 0x00 */
    unsigned int height;        /* 0x04 */
    unsigned int frames;        /* 0x08 */
    unsigned int frameNum;      /* 0x0C */
} Bink;

typedef struct PS2BINKBUFFER {
    void *storage;              /* 0x00 */
    unsigned int pitch;         /* 0x04 */
    int width;                  /* 0x08 */
    int height;                 /* 0x0C */
    unsigned int format;        /* 0x10 */
} PS2BINKBUFFER;

typedef struct AglMovieVTable {
    char pad_00[8];
    short destroyOffset;        /* 0x08 */
    short destroyIndex;         /* 0x0A */
    void (*destroy)(void *self, int flags); /* 0x0C */
} AglMovieVTable;

typedef struct AglMovie {
    char name[0x100];
    Bink *bink;                 /* 0x100 */
    int state;                  /* 0x104 */
    float scaleX;               /* 0x108 */
    float scaleY;               /* 0x10C */
    AglMovieVTable *vtable;     /* 0x110 */
    PS2BINKBUFFER *buffer;      /* 0x114 */
    PS2BINKBUFFER bufferData;   /* 0x118 */
    char pad_12C[8];
} AglMovie;

extern int Ps2BinkInit__8AglMovie(void);
extern void Ps2BinkRelease__8AglMovie(void);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern AglMovie *__8AglMovie(void *self);
extern int Open__12AglMovieBasePCcUi(AglMovie *self, const char *name, unsigned int flags);
extern PS2BINKBUFFER *Ps2BinkBufferOpen__8AglMovieR13PS2BINKBUFFERUiUiUi(PS2BINKBUFFER *buffer, unsigned int width, unsigned int height, unsigned int depth);
extern void Close__8AglMovie(AglMovie *self);
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern const char D_FE_001125B0[];

AglMovie *Open__8AglMoviePCcUi(const char *name, unsigned int flags)
{
    if (Ps2BinkInit__8AglMovie()) {
        AglMovie *movie = __8AglMovie(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(AglMovie), 0, 16));

        if (!Open__12AglMovieBasePCcUi(movie, name, flags)) {
            if (movie != 0) {
                movie->vtable->destroy((char *)movie + movie->vtable->destroyOffset, 3);
            }
            Ps2BinkRelease__8AglMovie();
            return 0;
        }
        movie->buffer = Ps2BinkBufferOpen__8AglMovieR13PS2BINKBUFFERUiUiUi(&movie->bufferData, movie->bink->width, movie->bink->height, 32);
        if (movie->buffer != 0) {
            return movie;
        }
        Warn__6ApeLogPCce(Make__9ApeStringPCce(D_FE_001125B0, name));
        Close__8AglMovie(movie);
    }
    return 0;
}
