/* EnemyDropship_Create__FP4Moby -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers a new dropship with the track, sets up its two grid links, takes over the
 * speed of the player's vehicle and starts the engine sound.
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

typedef struct SoundHandle { unsigned int word_00, word_04; } SoundHandle;

typedef struct MobyRef { Moby *moby; } MobyRef;

extern MobyRef g_cvPMoby;
extern const SoundHandle D_L08_00321BD0;
extern void VehicleSection_RegisterDynamicMoby__FP4Moby(Moby *moby);
extern float ClankVehicle_GetSpeed__FPC4Moby(const Moby *moby);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);

static __inline__ void InitLink(TransientLink *link, Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

void EnemyDropship_Create__FP4Moby(Moby *self)
{
    EnemyDropship *ship = self->state;

    VehicleSection_RegisterDynamicMoby__FP4Moby(self);
    InitLink(&ship->links[0], self);
    InitLink(&ship->links[1], self);
    ship->speed = ClankVehicle_GetSpeed__FPC4Moby(g_cvPMoby.moby);
    ship->field_1A8 = 0;
    ship->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L08_00321BD0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
