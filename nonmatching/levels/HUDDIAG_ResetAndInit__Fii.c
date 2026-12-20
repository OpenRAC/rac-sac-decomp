/* HUDDIAG_ResetAndInit__Fii -- 436 bytes. FE.REL 0x0381D0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x4D; 7 of 109 words differ.
 * Two callee-saved registers are swapped: the table address and the
 * row-index address use each other's registers, and the loop compare uses a
 * different temporary. All other instructions match. Mismatch class is
 * register allocation.
 *
 * Resets the HUD diagnostic window: terminates the previous one, clears
 * state, positions the frame at the requested point from a bounding box,
 * redraws the font window defaults and hides six widget rows, returning the
 * current row index.
 *
 * Reopen with the two table references declared or first used in the
 * opposite order, or with the row-table access split into a base pointer
 * plus index; the diff is two swapped saved registers plus one loop-compare
 * temporary, so both need to be addressed.
 */
typedef struct {
    char pad_00[0x14];
    int w14;
} Window;

typedef struct {
    int p;
    char pad_04[0x14];
} Row;

typedef struct {
    int w0;
    int w4;
    Row row[1];
} Table;

extern Window D_FE_001B2A20;
extern char D_FE_001B2A00[0x20];
extern Table D_FE_000FB740;
extern int D_FE_000FB710;
extern int D_FE_000FB714;
extern int D_FE_000FB71C;
extern int D_FE_000FB72C;
extern int D_FE_000FB73C;

extern void *memset(void *p, int v, unsigned int n);
extern void HUDDIAG_Terminate__Fb(int v);
extern void HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int id, int *box, float f);
extern int GetCenterX__17HUD_BoundingBox16(int *box);
extern int GetCenterY__17HUD_BoundingBox16(int *box);
extern int GetWidth__17HUD_BoundingBox16(int *box);
extern int GetHeight__17HUD_BoundingBox16(int *box);
extern void HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
    void *win, short x, short y, short w, short h, unsigned int color);
extern void HUD_SetWidgetVisibility__FUib(unsigned int id, int vis);

int HUDDIAG_ResetAndInit__Fii(int x, int y)
{
    int r[4];
    unsigned int i;

    HUDDIAG_Terminate__Fb(0);
    D_FE_000FB71C = 1;
    memset(D_FE_001B2A00, 0, 0x20);
    D_FE_000FB72C = 0;
    D_FE_001B2A20.w14 = 0;
    D_FE_000FB73C = 0;
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(D_FE_000FB740.w4, r, 0.0f);
    D_FE_000FB710 = x - GetCenterX__17HUD_BoundingBox16(r);
    D_FE_000FB714 = y - GetCenterY__17HUD_BoundingBox16(r);
    r[0] += D_FE_000FB710;
    r[2] += D_FE_000FB710;
    r[1] += D_FE_000FB714;
    r[3] += D_FE_000FB714;
    HUD_FontPrintWindowSetStructDefaults__FP20tFontPrintWindowDatassssUi(
        &D_FE_001B2A20, GetCenterX__17HUD_BoundingBox16(r), GetCenterY__17HUD_BoundingBox16(r),
        GetWidth__17HUD_BoundingBox16(r), GetHeight__17HUD_BoundingBox16(r), 0x40602020);
    D_FE_001B2A20.w14 = 0;
    i = 0;
    do {
        HUD_SetWidgetVisibility__FUib(D_FE_000FB740.row[D_FE_000FB73C].p, 0);
        i++;
    } while (i < 6);
    return D_FE_000FB73C;
}
