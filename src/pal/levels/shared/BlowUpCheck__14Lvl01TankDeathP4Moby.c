/* BlowUpCheck__14Lvl01TankDeathP4Moby -- 172 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Blows the tank up on the frame its death animation passes 1.667 seconds, and
 * goes to phase 2 when the animation is over.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct AnimState {
    char pad_00[0x10];
    float rate;                     /* 0x10 */
} AnimState;

typedef struct Moby {
    char matrix[0x30];              /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    float w;                        /* 0x3C */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    AnimState *anim;                /* 0x48 */
    char pad_4C[8];
    struct TankParams *params;      /* 0x54 */
    struct TankState *state;        /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

struct Lvl01TankDeath;

typedef struct VirtualEntry {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*func)(void *self, Moby *moby); /* 0x04 */
} VirtualEntry;

typedef struct TankDeathVtable {
    char pad_00[0x80];
    VirtualEntry blowUp;            /* 0x80 */
} TankDeathVtable;

typedef struct Lvl01TankDeath {
    char pad_00[8];
    const TankDeathVtable *vtable;  /* 0x08 */
} Lvl01TankDeath;

#define BLOW_UP_TIME (50.0f / 30.0f)

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);

void BlowUpCheck__14Lvl01TankDeathP4Moby(Lvl01TankDeath *self, Moby *moby)
{
    float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

    if (time <= BLOW_UP_TIME && time + moby->anim->rate * (1.0f / 25.0f) > BLOW_UP_TIME) {
        const VirtualEntry *entry = &self->vtable->blowUp;

        entry->func((char *)self + entry->delta, moby);
    }
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        moby->phase = 2;
    }
}
