/* OperaTicketManager_NotifyButterflyComboBroken__FUi -- 204 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Awards 600 points per butterfly for a finished combo of three or more and shows
 * the total above the player.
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

void OperaTicketManager_NotifyButterflyComboBroken__FUi(unsigned int count)
{
    if ((int)count >= 3) {
        VEC3 offset;
        char text[64];
        int points;

        points = OperaTicketManager_AwardPoints__Fib(count * 600, 1);
        SetTextOffset(&offset, 3.0f);
        sprintf(text, D_L18_0024D198, GetStr__Fi(0xA4E), count, points);
        OperaTicketManager_AddFloatingText__FPCcPC4VEC3UiP4Moby(text, &offset, 0xFFFF9999, g_pActivePlayer->moby);
    }
}
