/* Close__8AglMovie -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes the movie base, closes the Bink buffer if one is attached, deletes the
 * movie through its virtual destructor and releases Bink. The retail code tests
 * the movie pointer before the delete, although it has already read through it.
 */

typedef struct AglMovie AglMovie;

typedef struct AglMovieVtable {
    char pad_00[8];             /* 0x00 */
    short delta;                /* 0x08 */
    char pad_0A[2];             /* 0x0A */
    void (*destroy)(void *self, int flags);   /* 0x0C */
} AglMovieVtable;

struct AglMovie {
    char pad_000[0x110];
    AglMovieVtable *vtable;     /* 0x110 */
    void *bink;                 /* 0x114 */
};

extern void Close__12AglMovieBase(AglMovie *self);
extern void Ps2BinkBufferClose__8AglMovieP13PS2BINKBUFFER(void *bink);
extern void Ps2BinkRelease__8AglMovie(void);

void Close__8AglMovie(AglMovie *self)
{
    Close__12AglMovieBase(self);
    if (self->bink != 0) {
        Ps2BinkBufferClose__8AglMovieP13PS2BINKBUFFER(self->bink);
        self->bink = 0;
    }
    if (self != 0) {
        AglMovieVtable *vt = self->vtable;
        vt->destroy((char *)self + vt->delta, 3);
    }
    Ps2BinkRelease__8AglMovie();
}
