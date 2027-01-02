/* GCS_GameStateUpdate__Fv -- 284 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the state of the space combat game: the dialog at its end, and the fade to white
 * that completes the level.
 */

typedef struct GCS {
    char pad0[0x44040];
    unsigned int state;
    float fadeTimer;
    char pad44048[0x28];
    float fade;
} GCS;

extern GCS g_gcs;
extern void GCSHIP_DisablePlayerControl__Fv(void);
extern void GCS_DoEndgameDialog__Fv(void);
extern void GCS_CompleteLevel__Fv(void);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer, unsigned char frames, int force);
extern float ceilf(float x);

void GCS_GameStateUpdate__Fv(void)
{
    g_gcs.fade = 0.0f;
    switch (g_gcs.state) {
    case 0:
    case 1:
        break;
    case 3:
        GCSHIP_DisablePlayerControl__Fv();
        GCS_DoEndgameDialog__Fv();
        break;
    case 2:
        GCSHIP_DisablePlayerControl__Fv();
        break;
    case 4:
        GCSHIP_DisablePlayerControl__Fv();
        g_gcs.fade = 1.0f - g_gcs.fadeTimer / 75.0f;
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFFFFFFFF, (int)ceilf(255.0f / 75.0f), 32, 2, 0);
        g_gcs.fadeTimer -= 1.0f;
        if (g_gcs.fadeTimer < 0.0f)
            GCS_CompleteLevel__Fv();
        break;
    }
}
