/* SCRNMAINMENU_SetMenuDataHackery__Fv -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses which entries of the main menu can be used, from the character that is played:
 * the first one is always there, two others depend on the character, and a last one is
 * switched on in every case.
 *
 * Characters 1 and 0 have two branches with the same statements. The retail code holds them
 * once, but between the two tests: the second test jumps back to the statements of the first.
 */

typedef struct tPAUSEMENU_NODE {
    char pad_00[0xCC];
    unsigned char mapAvail;         /* 0xCC */
    unsigned char mapItemAvail;     /* 0xCD */
    char pad_CE[0x1A];
} tPAUSEMENU_NODE;

typedef struct PlayerInfo {
    char pad_00[0x44];
    int character;                  /* 0x44 */
} PlayerInfo;

typedef struct PLAYER {
    char pad_000[0x574];
    PlayerInfo *info;               /* 0x574 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern tPAUSEMENU_NODE D_L01_00262938;

/* The flags of three other entries. */
extern unsigned char D_L01_00262AEC;
extern unsigned char D_L01_00262CBC;
extern unsigned char D_L01_00262F74;

static __inline__ int GetCharacter(void)
{
    return g_pActivePlayer->info->character;
}

static __inline__ int IsCharacter(int character)
{
    return g_pActivePlayer->info->character == character;
}

void SCRNMAINMENU_SetMenuDataHackery__Fv(void)
{
    D_L01_00262938.mapAvail = 1;
    D_L01_00262938.mapItemAvail = 1;
    if (IsCharacter(1)) {
        D_L01_00262AEC = 1;
        D_L01_00262CBC = 1;
        D_L01_00262F74 = 1;
    } else if (GetCharacter() == 0) {
        D_L01_00262AEC = 1;
        D_L01_00262CBC = 1;
        D_L01_00262F74 = 1;
    } else if (GetCharacter() == 3 || GetCharacter() == 2) {
        D_L01_00262AEC = 0;
        D_L01_00262CBC = 1;
        D_L01_00262F74 = 1;
    } else {
        D_L01_00262AEC = 0;
        D_L01_00262CBC = 0;
        D_L01_00262F74 = 1;
    }
}
