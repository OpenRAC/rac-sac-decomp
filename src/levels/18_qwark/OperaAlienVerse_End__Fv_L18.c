/* OperaAlienVerse_End__Fv -- 20 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

typedef struct OperaMoby {
    char pad[0x45];
    unsigned char state;
} OperaMoby;

extern OperaMoby *g_alienVerse_L18_2141D0;

void OperaAlienVerse_End__Fv(void)
{
    g_alienVerse_L18_2141D0->state = 3;
}
