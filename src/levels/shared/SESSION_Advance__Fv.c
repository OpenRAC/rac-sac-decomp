/* SESSION_Advance__Fv -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the session number; when it wraps to zero the session is reset
 * and the number moves on past zero.
 */

extern int D_L01_002535AC;
extern void SESSION_Reset__Fv(void);

void SESSION_Advance__Fv(void)
{
    if (++D_L01_002535AC == 0) {
        SESSION_Reset__Fv();
        D_L01_002535AC++;
    }
}
