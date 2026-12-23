/* Spawn__11StaticTrailP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches the trail to a moby, resets it through its virtual method and clears
 * its timers.
 */

typedef struct Moby Moby;

typedef struct StaticTrailVtable {
    char pad_00[0x18];
    short startDelta;           /* 0x18 */
    short startIndex;
    int (*start)(void *self, Moby *moby);
    short killDelta;            /* 0x20 */
    short killIndex;
    int (*kill)(void *self, Moby *moby);
    short updateDelta;          /* 0x28 */
    short updateIndex;
    void (*update)(void *self);
} StaticTrailVtable;

typedef struct StaticTrail {
    int unk_00;
    int unk_04;
    const StaticTrailVtable *vtable; /* 0x08 */
    unsigned char active;       /* 0x0C */
    char pad_0D[0x3];
    int unk_10;
    Moby *moby;                 /* 0x14 */
    float unk_18;               /* 0x18 */
    float emission;             /* 0x1C */
    int unk_20;
    struct StaticTrail *next;   /* 0x24 */
} StaticTrail;

void Spawn__11StaticTrailP4Moby(StaticTrail *self, Moby *moby)
{
    self->moby = moby;
    self->active = 1;
    self->vtable->start((char *)self + self->vtable->startDelta, moby);
    self->unk_18 = self->emission = 0.0f;
}
