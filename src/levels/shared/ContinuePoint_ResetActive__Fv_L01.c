/* ContinuePoint_ResetActive__Fv -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forgets the active continue point and marks the recorded one as not valid.
 */

typedef struct GlobalVars {
    char pad_0000[0xF755];
    unsigned char continuePointValid; /* 0xF755 */
} GlobalVars;

extern GlobalVars *pGV;
extern struct Moby *D_L01_0026B608;

void ContinuePoint_ResetActive__Fv(void)
{
    pGV->continuePointValid = 0;
    D_L01_0026B608 = 0;
}
