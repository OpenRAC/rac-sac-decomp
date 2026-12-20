/* GAMEMAP_WorldToMap__FffPfT2 -- 560 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Maps a point from the current view rectangle into its target rectangle;
 * the scale factors are cached in the view on first use.
 */
/* Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0A7CA0.c. */
typedef struct View {
    char pad_00[4];
    float x0;
    float y0;
    float x1;
    float y1;
    float u0;
    float v0;
    float u1;
    float v1;
    unsigned char ready;
    char pad_29[3];
    float sx;
    float sy;
    float w;
    float h;
} View;

extern View *D_FE_000FC670[][3];
extern int D_FE_000FB7F4[1];
extern int D_FE_000FB7F8[1];
extern unsigned char D_FE_000FC7F8;
extern float D_FE_000FC7F0;
extern float D_FE_000FC7F4;

extern int GAMEMAP_HacksSayShowMap__FUi(unsigned int index);
extern int GAMEMAP_ThisLevelHasMaps__FUi(unsigned int index);
extern int GAMEMAP_IsMapValid__Fv(void);

static __inline__ View *GetView(void)
{
    return D_FE_000FC670[D_FE_000FB7F4[0]][D_FE_000FB7F8[0]];
}

void GAMEMAP_WorldToMap__FffPfT2(float px, float py, float *ox, float *oy)
{
    View *v;
    float t;

    if (GAMEMAP_HacksSayShowMap__FUi(D_FE_000FB7F4[0]) != 0 && GAMEMAP_ThisLevelHasMaps__FUi(D_FE_000FB7F4[0]) != 0 && GAMEMAP_IsMapValid__Fv() != 0) {
        if (GetView()->ready == 0) {
            GetView()->sx = 1.0f / (GetView()->u1 - GetView()->u0);
            GetView()->sy = 1.0f / (GetView()->v1 - GetView()->v0);
            GetView()->w = GetView()->x1 - GetView()->x0;
            GetView()->h = GetView()->y1 - GetView()->y0;
            GetView()->ready = 1;
        }
        v = GetView();
        t = (py - v->v0) * v->sy;
        *ox = (px - v->u0) * v->sx * v->w + v->x0;
        *oy = t * GetView()->h + GetView()->y0;
        if (D_FE_000FC7F8 != 0) {
            *ox = *ox + D_FE_000FC7F0;
            *oy = *oy + D_FE_000FC7F4;
        }
    }
}
