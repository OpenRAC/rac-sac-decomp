/* GAMEMAP_UpdateFogMap__FP4VEC4 -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the map is valid, converts a world position to map coordinates and
 * clears the fog in a circle around that point.
 */

typedef struct VEC4 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} VEC4;

extern int GAMEMAP_IsMapValid__Fv(void);
extern void GAMEMAP_WorldToMap__FffPfT2(float x, float z, float *mapX, float *mapY);
extern void GAMEMAP_PaintFogCircle__FUsUs(unsigned short x, unsigned short y);

void GAMEMAP_UpdateFogMap__FP4VEC4(VEC4 *pos)
{
    float mapX;
    float mapY;

    if (GAMEMAP_IsMapValid__Fv()) {
        mapX = 0.0f;
        mapY = 0.0f;
        GAMEMAP_WorldToMap__FffPfT2(pos->x, pos->z, &mapX, &mapY);
        GAMEMAP_PaintFogCircle__FUsUs((int)mapX, (int)mapY);
    }
}
