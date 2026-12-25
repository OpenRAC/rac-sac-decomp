/* EnemyDropship_Term__FP4Moby -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the dropship off the track, removes its two grid links and stops the engine
 * sound.
 */

typedef struct TransientLink {
    struct TransientLink *next;             /* 0x00 */
    char pad_04[8];
    unsigned short flags;                   /* 0x0C */
    unsigned char kind;                     /* 0x0E */
    struct Moby *owner;                     /* 0x10 */
    struct TransientLink *previous;         /* 0x14 */
} TransientLink;

typedef struct EnemyDropship {
    TransientLink links[2];                 /* 0x000 */
    char pad_030[0x174];
    float speed;                            /* 0x1A4 */
    int field_1A8;                          /* 0x1A8 */
    unsigned int sound;                     /* 0x1AC */
} EnemyDropship;

typedef struct Moby {
    char pad_00[0x58];
    EnemyDropship *state;                   /* 0x58 */
} Moby;

extern void VehicleSection_RemoveDynamicMoby__FP4Moby(Moby *moby);
extern void MOBY_StopSound__FUi(unsigned int handle);

static __inline__ void Unlink(TransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

void EnemyDropship_Term__FP4Moby(Moby *self)
{
    EnemyDropship *ship = self->state;

    VehicleSection_RemoveDynamicMoby__FP4Moby(self);
    Unlink(&ship->links[0]);
    Unlink(&ship->links[1]);
    MOBY_StopSound__FUi(ship->sound);
}
