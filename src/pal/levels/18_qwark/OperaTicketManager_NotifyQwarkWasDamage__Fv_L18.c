/* OperaTicketManager_NotifyQwarkWasDamage__Fv -- 204 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Takes a quarter of the score away when Qwark is damaged and shows the penalty
 * above the player.
 * The result of the award call is not used.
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
extern int D_L18_002144F8;
extern const char D_L18_0024D190[]; /* "%s  %+i" */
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

void OperaTicketManager_NotifyQwarkWasDamage__Fv(void)
{
    VEC3 offset;
    char text[64];
    int points = (int)(D_L18_002144F8 * -0.25f);

    OperaTicketManager_AwardPoints__Fib(points, 0);
    SetTextOffset(&offset, 3.0f);
    sprintf(text, D_L18_0024D190, GetStr__Fi(0x7C9), points);
    OperaTicketManager_AddFloatingText__FPCcPC4VEC3UiP4Moby(text, &offset, 0xFF3333FF, g_pActivePlayer->moby);
}
