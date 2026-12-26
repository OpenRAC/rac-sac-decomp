/* Play__8AglMovie -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Centres the movie on the screen, decodes the next frame when it is due and
 * draws the current one.  The state tells when the last frame was reached.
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

typedef struct AglMovie {
    char name[0x100];
    Bink *bink;                 /* 0x100 */
    int state;                  /* 0x104 */
    float scaleX;               /* 0x108 */
    float scaleY;               /* 0x10C */
    void *vtable;               /* 0x110 */
    PS2BINKBUFFER *buffer;      /* 0x114 */
} AglMovie;

typedef struct AglGlobals {
    char pad_00[4];
    unsigned short screenWidth;     /* 0x04 */
    unsigned short screenHeight;    /* 0x06 */
} AglGlobals;

extern AglGlobals gaglGlobals;

extern void Play__12AglMovieBase(AglMovie *self);
extern void Ps2BinkBufferSetOffset__8AglMovieP13PS2BINKBUFFERii(PS2BINKBUFFER *buffer, int x, int y);
extern int Ps2BinkBufferLock__8AglMovieP13PS2BINKBUFFER(PS2BINKBUFFER *buffer);
extern void Ps2BinkBufferUnlock__8AglMovieP13PS2BINKBUFFER(PS2BINKBUFFER *buffer);
extern void Ps2BinkBufferBlit__8AglMovieP13PS2BINKBUFFER(AglMovie *self, PS2BINKBUFFER *buffer);
extern int BinkWait(Bink *bink);
extern int BinkDoFrame(Bink *bink);
extern void BinkNextFrame(Bink *bink);
extern int BinkCopyToBuffer(Bink *bink, void *dest, int pitch, unsigned int height, unsigned int x, unsigned int y, unsigned int flags);

#define MAX(a, b) ({ int first = (a); int second = (b); first < second ? second : first; })

void Play__8AglMovie(AglMovie *self)
{
    int x;
    int y;

    if (self->bink == 0 || self->buffer == 0) {
        self->state = 2;
        return;
    }
    Play__12AglMovieBase(self);
    x = MAX((gaglGlobals.screenWidth - (int)(self->buffer->width * self->scaleX)) / 2, 0);
    y = MAX((gaglGlobals.screenHeight - (int)(self->buffer->height * self->scaleY)) / 2, 0);
    Ps2BinkBufferSetOffset__8AglMovieP13PS2BINKBUFFERii(self->buffer, x, y);
    if (!BinkWait(self->bink)) {
        BinkDoFrame(self->bink);
        if (Ps2BinkBufferLock__8AglMovieP13PS2BINKBUFFER(self->buffer)) {
            BinkCopyToBuffer(self->bink, self->buffer->storage, self->buffer->pitch, self->buffer->height, 0, 0, self->buffer->format);
            Ps2BinkBufferUnlock__8AglMovieP13PS2BINKBUFFER(self->buffer);
        }
        Ps2BinkBufferBlit__8AglMovieP13PS2BINKBUFFER(self, self->buffer);
        if (self->bink->frameNum == self->bink->frames) {
            self->state = 1;
        } else {
            BinkNextFrame(self->bink);
        }
    } else {
        Ps2BinkBufferBlit__8AglMovieP13PS2BINKBUFFER(self, self->buffer);
    }
}
