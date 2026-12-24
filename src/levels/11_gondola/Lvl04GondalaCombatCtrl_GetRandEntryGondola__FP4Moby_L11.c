/* Lvl04GondalaCombatCtrl_GetRandEntryGondola__FP4Moby -- 168 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks at random one of the gondolas through which enemies may enter, or none.
 */

/* A list moby counts its entries in its mode and keeps them as its params. */
typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
} Moby;

typedef struct GondolaParams {
    char pad_00[0x1C];
    unsigned char isEntry;          /* 0x1C */
} GondolaParams;

typedef struct CombatCtrlParams {
    char pad_00[0xC];
    Moby *gondolas;                 /* 0x0C */
} CombatCtrlParams;

extern int rand(void);

static __inline__ Moby **At(const Moby *list, unsigned int i)
{
    return &((Moby **)list->params)[i];
}

Moby *Lvl04GondalaCombatCtrl_GetRandEntryGondola__FP4Moby(Moby *self)
{
    Moby *entries[8];
    Moby *list = ((CombatCtrlParams *)self->params)->gondolas;
    int count = 0;
    unsigned int i;

    for (i = 0; i < list->mode; i++) {
        Moby *gondola = *At(list, i);

        if (((GondolaParams *)gondola->params)->isEntry)
            entries[count++] = gondola;
    }
    if (count != 0)
        return entries[rand() % count];
    return 0;
}
