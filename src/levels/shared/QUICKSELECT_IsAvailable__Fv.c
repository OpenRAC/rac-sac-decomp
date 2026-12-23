/* QUICKSELECT_IsAvailable__Fv -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the quick select menu may be opened: never while it is blocked,
 * always in mode 4, otherwise only while one of the first two gadget slots is in use.
 */

typedef struct GadgetState {
    char pad_00[0x44];
    int current;                    /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_000[0x574];
    GadgetState *gadgets;           /* 0x574 */
} PLAYER;

typedef struct PlayerRef {
    PLAYER *player;                 /* 0x00 */
} PlayerRef;

typedef struct QuickSelect {
    char pad_00[0x2C];
    int mode;                       /* 0x2C */
    int blocked;                    /* 0x30 */
} QuickSelect;

extern QuickSelect D_L01_003A9228;
extern PlayerRef g_pActivePlayer;

int QUICKSELECT_IsAvailable__Fv(void)
{
    int current;

    if (D_L01_003A9228.blocked != 0)
        return 0;
    if (D_L01_003A9228.mode == 4)
        return 1;
    current = g_pActivePlayer.player->gadgets->current;
    switch (current) {
    case 0:
    case 1:
        return 1;
    }
    return 0;
}
