/* HEALTHUP_Start__FP6PLAYER -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the health-up effect: first phase, 90 frames long. The player is not
 * used.
 */

typedef struct PLAYER PLAYER;

typedef struct HEALTHUP_State {
    int phase;                  /* 0x00 */
    float introTime;            /* 0x04 */
    float moveTime;             /* 0x08 */
    float sparkTime;            /* 0x0C */
    unsigned char unk_10;       /* 0x10 */
} HEALTHUP_State;

extern HEALTHUP_State g_Healthup;

void HEALTHUP_Start__FP6PLAYER(PLAYER *player)
{
    g_Healthup.phase = 1;
    g_Healthup.introTime = 90.0f;
    g_Healthup.unk_10 = 1;
}
