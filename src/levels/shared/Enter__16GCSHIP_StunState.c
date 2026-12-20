/* Enter__16GCSHIP_StunState -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the ship's blend value and starts the stun animation blend from it.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_137898.c.
 */

typedef struct {
    char pad_00[0x138];
    float blend; /* 0x138 */
} Rig;

typedef struct GCSHIP_StunState GCSHIP_StunState;

extern Rig g_gcship;
extern void GCSHIP_AnimBlendActive__F10GCS_AnimIDff(int anim, float value, float step);

void Enter__16GCSHIP_StunState(GCSHIP_StunState *self)
{
    g_gcship.blend = 0;
    GCSHIP_AnimBlendActive__F10GCS_AnimIDff(1, g_gcship.blend, 0.15f);
}
