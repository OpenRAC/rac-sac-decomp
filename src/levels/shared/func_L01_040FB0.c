/* func_L01_040FB0 -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Callback of the arena: clears the running challenge and starts the first one again.
 */

typedef struct LevelId {
    int id;
} LevelId;

extern LevelId G_levelId;

typedef struct GlobalVars {
    char pad_000[0xED8];
    int field_ED8;                  /* 0xED8 */
} GlobalVars;

extern GlobalVars *pGV;
extern void Arena_StartChallenge__FUii(unsigned int challenge, int level);

/* Starts the first challenge again. */
void func_L01_040FB0(void)
{
    pGV->field_ED8 = 0;
    Arena_StartChallenge__FUii(0, G_levelId.id);
}
