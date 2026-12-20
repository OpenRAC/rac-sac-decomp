/* CrateTeleporter_Init__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the crate teleporter: clears its state record, starts its current
 * state, copies the current state byte into the record and a flag byte from the
 * linked record into the object, then returns 1.
 *
 * Adapted from rac5-sm-decomp src/levels/07_dreamtime/LEVEL_07_15F670.c.
 */
extern void *memset(void *p, int c, unsigned int n);
extern void CTP_SetState__FP4MobyUc(void *moby, unsigned char state);

typedef struct CrateTeleporterRec {
    char pad_00[0x14];
    int f14;                 /* 0x14 */
    int f18;                 /* 0x18 */
} CrateTeleporterRec;

typedef struct CrateTeleporterLink {
    char pad_00[0x0C];
    unsigned char b0C;       /* 0x0C */
} CrateTeleporterLink;

typedef struct CrateTeleporterMoby {
    char pad_00[0x45];
    unsigned char state;     /* 0x45 */
    char pad_46[0x0E];
    CrateTeleporterLink *link; /* 0x54 */
    CrateTeleporterRec *rec;   /* 0x58 */
    char pad_5C[0x1A];
    unsigned char b76;       /* 0x76 */
} CrateTeleporterMoby;

int CrateTeleporter_Init__FP4Moby(CrateTeleporterMoby *self)
{
    CrateTeleporterRec *rec = self->rec;
    CrateTeleporterLink *link = self->link;

    memset(rec, 0, 0x1C);
    CTP_SetState__FP4MobyUc(self, self->state);
    rec->f14 = self->state;
    self->b76 = link->b0C;
    rec->f18 = 0;
    return 1;
}
