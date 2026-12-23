/* GetDesiredState__5Glide -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leaves the glide for the state that fits the ground below Clank (landing,
 * drowning, bouncing, fatal fall) or for a ledge grab, and goes on gliding only
 * while the button is held.
 */

typedef struct CLANK {
    char pad_00[0xAE8];
    char postJump[0xB0];        /* 0xAE8 */
    char fall[0x1C];            /* 0xB98 */
    char ledgeGrab[0x14C];      /* 0xBB4 */
    char drown[0x10];           /* 0xD00 */
    char bounce[0x18];          /* 0xD10 */
    char noWalkFall[0x18];      /* 0xD28 */
} CLANK;

typedef struct StateContext {
    char pad_00[0x10];
    CLANK *clank;               /* 0x10 */
} StateContext;

typedef struct Glide {
    int unk_00;
    StateContext *context;      /* 0x04 */
} Glide;

typedef struct PLAYER {
    char pad_00[0x94];
    unsigned int buttons;       /* 0x94 */
} PLAYER;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short altControls; /* 0x42 */
} GlobalVars;

extern PLAYER *g_pActivePlayer;
extern GlobalVars *pGV;

extern int CLANK_GetFallState__FP5CLANKf(CLANK *clank, float height);
extern int CanActivate__9LedgeGrab(void *self);

void *GetDesiredState__5Glide(Glide *self)
{
    CLANK *clank = self->context->clank;
    int fall = CLANK_GetFallState__FP5CLANKf(clank, 0.1f);
    void *ledgeGrab;
    unsigned int buttons;

    if (fall == 1)
        return clank->postJump;
    if (fall == 3)
        return clank->drown;
    if (fall == 2)
        return clank->noWalkFall;
    if (fall == 4)
        return clank->bounce;

    ledgeGrab = clank->ledgeGrab;
    if (CanActivate__9LedgeGrab(ledgeGrab))
        return ledgeGrab;

    buttons = g_pActivePlayer->buttons;
    if (buttons & 0x80)
        return self;
    if (pGV->altControls && (buttons & 0x100))
        return self;
    return clank->fall;
}
