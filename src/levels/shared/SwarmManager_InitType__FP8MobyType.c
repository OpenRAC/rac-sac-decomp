/* SwarmManager_InitType__FP8MobyType -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the four moby types that the swarm uses and keeps them.
 * Its own type is not used.
 */

typedef struct MobyType MobyType;

extern MobyType *MOBY_GetType__FUi(unsigned int id);

extern MobyType *D_L03_002966A4;
extern MobyType *D_L03_002966A8;
extern MobyType *D_L03_002966AC;
extern MobyType *D_L03_002966B0;

static __inline__ void FindType(MobyType **out, unsigned int id)
{
    *out = MOBY_GetType__FUi(id);
}

void SwarmManager_InitType__FP8MobyType(MobyType *type)
{
    FindType(&D_L03_002966A8, 0x4A5B389E);
    FindType(&D_L03_002966A4, 0x804865E2);
    FindType(&D_L03_002966AC, 0x78F48A6C);
    FindType(&D_L03_002966B0, 0x23823240);
}
