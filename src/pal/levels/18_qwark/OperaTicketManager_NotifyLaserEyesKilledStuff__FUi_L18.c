/* OperaTicketManager_NotifyLaserEyesKilledStuff__FUi -- 236 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Awards points from a table when the laser eyes killed seven or more targets at
 * once and shows the total above the player. The table holds six values, but the index
 * is limited to 6, not 5: for thirteen or more targets the original reads the word that
 * follows the table.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

struct Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    struct Moby *moby; /* 0x260 */
} PLAYER;

extern VEC3 g_zeroVec3;
extern PLAYER *g_pActivePlayer;
extern const int D_L18_0024D1A8[];
extern const char D_L18_0024D198[]; /* "%s x%i  %+i" */
extern int OperaTicketManager_AwardPoints__Fib(int points, int scaleByVerse);
extern void OperaTicketManager_AddFloatingText__FPCcPC4VEC3UiP4Moby(const char *text, const VEC3 *offset, unsigned int color, struct Moby *moby);
extern char *GetStr__Fi(int id);
extern int sprintf(char *out, const char *format, ...);

/* The place of a floating text above the player. */
static __inline__ void SetTextOffset(VEC3 *offset, float height)
{
    offset->x = g_zeroVec3.x;
    offset->y = g_zeroVec3.y + height;
    offset->z = g_zeroVec3.z;
}

static __inline__ unsigned int Min(unsigned int a, unsigned int b)
{
    return b < a ? b : a;
}

void OperaTicketManager_NotifyLaserEyesKilledStuff__FUi(unsigned int count)
{
    if ((int)count >= 7) {
        VEC3 offset;
        char text[64];
        int points;

        points = OperaTicketManager_AwardPoints__Fib(D_L18_0024D1A8[Min(count - 7, 6)], 1);
        SetTextOffset(&offset, 3.0f);
        sprintf(text, D_L18_0024D198, GetStr__Fi(0x7CF), count, points);
        OperaTicketManager_AddFloatingText__FPCcPC4VEC3UiP4Moby(text, &offset, 0xFFFF9999, g_pActivePlayer->moby);
    }
}
