/* OmniKeyController_DrawTile__FP4MobyP11OmniKeyTile -- 284 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws a tile around its position. While its timer runs, the tile flashes with
 * another texture and a sound plays at the start of every flash. The result of the
 * sound call is not used.
 */

struct Moby;

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct SoundHandle { unsigned int word_00, word_04; } SoundHandle;

typedef struct OmniKeyTile {
    int kind;                   /* 0x00 */
    float x;                    /* 0x04 */
    float y;                    /* 0x08 */
    char pad_0C[4];
    int timer;                  /* 0x10 */
    char pad_14[4];
} OmniKeyTile;

extern const SoundHandle D_L04_003D14C8;
extern unsigned int D_L04_003D14F4;         /* material */
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SoundHandle *h, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void OmniKeyController_DrawTile__FP4MobyiiiiUiUiUib(struct Moby *moby, int x, int y, int w, int h, unsigned int color, unsigned int material, unsigned int texture, int flag);

void OmniKeyController_DrawTile__FP4MobyP11OmniKeyTile(struct Moby *self, OmniKeyTile *tile)
{
    int flash = 0;

    if (tile->timer > 0) {
        int step = tile->timer % 8;

        if ((float)step < 4.0f) {
            flash = 1;
            if (step == 0)
                SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L04_003D14C8, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        }
        tile->timer--;
    }
    OmniKeyController_DrawTile__FP4MobyiiiiUiUiUib(self, tile->x - 10.0f, tile->y - 10.0f, 20, 20, 0xFFFFFFFF,
        D_L04_003D14F4, flash ? 182 : tile->kind, 1);
}
