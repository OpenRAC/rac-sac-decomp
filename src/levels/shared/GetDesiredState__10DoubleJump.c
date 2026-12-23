/* GetDesiredState__10DoubleJump -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the state that follows a double jump: one asked for by the pending
 * request, else the first of the ledge grab, the aerial attack and the glide
 * that can start, else the fall once the animation is over.
 */

struct Moby;

typedef struct HeroStates {
    char pad_000[0x260];
    struct Moby *moby;              /* 0x260 */
    char pad_264[0xAE8 - 0x264];
    char state_AE8[0xC];            /* 0xAE8 */
    char glide[0xA4];               /* 0xAF4 */
    char fall[0x1C];                /* 0xB98 */
    char ledgeGrab[0x11C];          /* 0xBB4 */
    char aerialAttack[0x30];        /* 0xCD0 */
    char state_D00[0x10];           /* 0xD00 */
    char state_D10[0x18];           /* 0xD10 */
    char state_D28[0x11F1 - 0xD28]; /* 0xD28 */
    unsigned char request;          /* 0x11F1 */
} HeroStates;

typedef struct StateOwner {
    char pad_00[0x10];
    HeroStates *hero;               /* 0x10 */
} StateOwner;

typedef struct DoubleJump {
    void *vtable;                   /* 0x00 */
    StateOwner *owner;              /* 0x04 */
} DoubleJump;

extern int CanActivate__9LedgeGrab(void *self);
extern int CanActivate__17ClankAerialAttack(void *self);
extern int CanActivate__5Glide(void *self);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);

void *GetDesiredState__10DoubleJump(DoubleJump *self)
{
    HeroStates *hero = self->owner->hero;

    if (hero->request == 1) {
        return hero->state_AE8;
    }
    if (hero->request == 3) {
        return hero->state_D00;
    }
    if (hero->request == 2) {
        return hero->state_D28;
    }
    if (hero->request == 4) {
        return hero->state_D10;
    }
    if (CanActivate__9LedgeGrab(hero->ledgeGrab)) {
        return hero->ledgeGrab;
    }
    if (CanActivate__17ClankAerialAttack(hero->aerialAttack)) {
        return hero->aerialAttack;
    }
    if (CanActivate__5Glide(hero->glide)) {
        return hero->glide;
    }
    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(hero->moby, 1)) {
        return hero->fall;
    }
    return self;
}
