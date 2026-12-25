/* HUDMOOTATOR_Refresh__FfUcf -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks whether the display is showing, without using the answer, then stores
 * how long it stays up, full opacity and the value rounded down to a whole
 * step and limited to the range 0 to 1.
 */

typedef struct {
    int frames;             /* 0x0 */
    int alpha;              /* 0x4 */
    float value;            /* 0x8 */
} MootatorData;

extern MootatorData HUDMOOTATOR_g_Data;

extern int HUDMOOTATOR_IsShowing__Fv(void);
extern float floorf(float x);

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    return *v < *lo ? lo : *hi < *v ? hi : v;
}

void HUDMOOTATOR_Refresh__FfUcf(float value, unsigned char frames, float step)
{
    float lo;
    float hi;

    HUDMOOTATOR_IsShowing__Fv();
    value = floorf(value / step) * step;
    lo = 0.0f;
    hi = 1.0f;
    value = *Clamp(&value, &lo, &hi);
    HUDMOOTATOR_g_Data.frames = frames;
    HUDMOOTATOR_g_Data.value = value;
    HUDMOOTATOR_g_Data.alpha = 255;
}
