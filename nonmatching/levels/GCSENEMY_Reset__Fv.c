/* GCSENEMY_Reset__Fv -- 116 bytes. LEVEL24.REL 0x0C4228 (2 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0.
 * This form links exactly at every placement, but only through a
 * construct the rules do not accept.
 * This attempt links exactly, but only through a forbidden construct: the
 * bomb troupe loop sets its end pointer equal to its start pointer and
 * loops while the advanced pointer equals that end, which is always false,
 * so the body runs once. The retail evidently contains a compare and branch
 * plus live pointer registers there. Without the loop the bytes no longer
 * match, because that compare and the pointer registers disappear.
 *
 * Resets the enemy missile troupe (two elements) and the enemy bomb troupe,
 * then refreshes the enemy configuration.
 *
 * Reopen with an authentic way to produce the single-element loop, such as
 * iterating over a one-element troupe array with a constant count or a
 * sizeof-derived bound, or when the bomb troupe's element count and type
 * are confirmed from a sibling.
 */
extern char g_gcsenemy_gun_missile_troupe[];
extern char g_gcsenemy_gun_bomb_troupe[];

extern void GCS_ResetEnemyMissileActorTroupe__FP27GCS_EnemyMissileActorTroupe(char *);
extern void GCS_ResetEnemyBombTroupe__FP19GCS_EnemyBombTroupe(char *);
extern void GCSENEMY_RefreshConfig__Fv(void);

void GCSENEMY_Reset__Fv(void)
{
    char *p;
    char *end;

    p = g_gcsenemy_gun_missile_troupe;
    end = p + 0x98;
    do {
        GCS_ResetEnemyMissileActorTroupe__FP27GCS_EnemyMissileActorTroupe(p);
        p += 0x4C;
    } while (p < end);
    p = g_gcsenemy_gun_bomb_troupe;
    end = p;
    do {
        GCS_ResetEnemyBombTroupe__FP19GCS_EnemyBombTroupe(p);
        p += 0x4C;
    } while (p == end);
    GCSENEMY_RefreshConfig__Fv();
}
