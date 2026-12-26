/* HUDMOOTATOR_Terminate__Fv -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

typedef struct HUDMootator {
    int a;
    int b;
} HUDMootator;

extern HUDMootator HUDMOOTATOR_g_Data;

void HUDMOOTATOR_Terminate__Fv(void)
{
    HUDMOOTATOR_g_Data.a = 0;
    HUDMOOTATOR_g_Data.b = 0;
}
