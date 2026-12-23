/* OperaTicketManager_AddFloatingText__FPCcPC4VEC3UiP4Moby -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a text into the first free floating text slot; texts that belong to the
 * player are shown one after the other.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct Moby Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                 /* 0x260 */
} PLAYER;

#define MAX_FLOATING_TEXTS 20

typedef struct FloatingTextInfo {
    VEC3 pos;                   /* 0x00 */
    Moby *owner;                /* 0x0C */
    float time;                 /* 0x10 */
    unsigned int color;         /* 0x14 */
    unsigned char active;       /* 0x18 */
} FloatingTextInfo;

typedef struct FloatingText {
    char text[0x40];            /* 0x00 */
    FloatingTextInfo info;      /* 0x40 */
} FloatingText;

typedef struct ActivePlayer {
    PLAYER *player;
} ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern FloatingText D_L18_0034D748[MAX_FLOATING_TEXTS];
extern float D_L18_0021450C;    /* delay of the next text over the player */
extern char *strcpy(char *dst, const char *src);

void OperaTicketManager_AddFloatingText__FPCcPC4VEC3UiP4Moby(const char *text, const VEC3 *pos, unsigned int color, Moby *owner)
{
    unsigned int i;

    for (i = 0; i < MAX_FLOATING_TEXTS; i++) {
        FloatingText *slot = &D_L18_0034D748[i];
        FloatingTextInfo *info = &slot->info;

        if (!info->active) {
            strcpy(slot->text, text);
            info->pos.x = pos->x;
            info->pos.y = pos->y;
            info->pos.z = pos->z;
            info->time = (owner != 0 && owner == g_pActivePlayer.player->moby) ? -D_L18_0021450C : 0.0f;
            info->color = color;
            info->owner = owner;
            info->active = 1;
            if (owner == g_pActivePlayer.player->moby) {
                D_L18_0021450C += 0.5f;
            }
            return;
        }
    }
}
