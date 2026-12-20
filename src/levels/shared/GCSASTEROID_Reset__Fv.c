/* GCSASTEROID_Reset__Fv -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets every asteroid troupe, then clears the flag word of each record in
 * the second list of the GCS block.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0FA640.c.
 */
struct S {
    char pad[0x44098];
    char *a;            /* 0x44098 */
    int an;             /* 0x4409C */
    char *b;            /* 0x440A0 */
    int bn;             /* 0x440A4 */
};
struct R { char pad[0x74]; int f; };
extern struct S g_gcs;
extern int g_gcsasteroid;
extern void GCSASTEROID_ResetTroupe__FP18GCSASTEROID_Troupe(char *p);

void GCSASTEROID_Reset__Fv(void)
{
    int i;
    struct R *p;
    struct R *e;

    g_gcsasteroid = 0;
    for (i = 0; i < g_gcs.an; i++) {
        GCSASTEROID_ResetTroupe__FP18GCSASTEROID_Troupe(g_gcs.a + i * 0x48);
    }
    p = (struct R *)g_gcs.b;
    e = p + g_gcs.bn;
    for (; p != e; p++) {
        p->f = 0;
    }
}
