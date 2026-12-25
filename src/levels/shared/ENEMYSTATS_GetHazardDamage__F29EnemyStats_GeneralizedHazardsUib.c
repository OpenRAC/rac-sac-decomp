/* ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the damage of a hazard for a level; each hazard has two values, chosen
 * by the last parameter.
 */

typedef int EnemyStats_GeneralizedHazards;

extern float G_HazardDamageLookup[][3][2];

float ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(
    EnemyStats_GeneralizedHazards hazard, unsigned int level,
    int alternate)
{
    return G_HazardDamageLookup[level][hazard][alternate];
}
