/* TreehouseMovieViewer_Update__FP4Mobyf -- 172 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * While the player stands in the viewer's trigger, shows its prompt and starts
 * the movie once the prompt is accepted.
 */

typedef struct {
    char pad_00[0x30];
    float pos[3];                   /* 0x30 */
} Player;

typedef struct {
    void *trigger;                  /* 0x00 */
} Params;

typedef struct {
    char pad_00[0x45];
    unsigned char movie;            /* 0x45 */
    char pad_46[0xE];
    Params *params;                 /* 0x54 */
} Moby;

extern Player *g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int kind, char *text, char *text2, char *text3, int flags);
extern int HUD_PromptGetLastInput__FPCc(const char *text);
extern void VID_MovieRequest__FUiUibPFPv_vPviT2(unsigned int level, unsigned int movie, unsigned char loop, void (*done)(void *), void *data, int priority, unsigned char skippable);

void TreehouseMovieViewer_Update__FP4Mobyf(Moby *self, float dt)
{
    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(self->params->trigger, g_pActivePlayer->pos)) {
        char *text = GetStr__Fi(self->movie == 13 ? 0x794 : 0x795);

        HUD_PromptShow__FiPcN21i(2, text, 0, 0, 0);
        if (HUD_PromptGetLastInput__FPCc(text) == 1)
            VID_MovieRequest__FUiUibPFPv_vPviT2(31, self->movie, 1, 0, 0, -1, 0);
    }
}
