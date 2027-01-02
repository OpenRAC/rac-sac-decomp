/* GCS_DisplayControlHelpPayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint -- 148 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows the help text on the controls or on the weapons of the giant battle, except in the
 * level that goes without them.
 */

struct GCS_CurvePoint;

typedef struct GCS_Payload {
    int unk_00;
    int kind;                               /* 0x04 */
} GCS_Payload;

typedef struct GCS {
    char pad_00[0x44048];
    float helpTimer;                        /* 0x44048 */
} GCS;

extern GCS g_gcs;
extern int G_levelId;
extern unsigned char G_SCRNOPTIONS_visited;
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int time, int a3, int a4);

/* Shows a help text by its name. */
#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 125, 1, 0); \
    } while (0)

void GCS_DisplayControlHelpPayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint(GCS_Payload *payload, const struct GCS_CurvePoint *point)
{
    g_gcs.helpTimer = 125.0f;
    if (G_levelId != 32) {
        if (payload->kind == 4) {
            HUDHELP_showHelp__FPCciUibT3(0, -9, 125, 1, 0);
        } else {
            SHOW_HELP("ht_gc_weapons", -167);
        }
    }
    G_SCRNOPTIONS_visited = 0;
}
