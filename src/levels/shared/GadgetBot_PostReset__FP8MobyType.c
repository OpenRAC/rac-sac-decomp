/* GadgetBot_PostReset__FP8MobyType -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the gadget bots around the player bot after a reset, except in level
 * 15 or when the byte at 0xF755 of the global variables is 0.
 */

struct MobyType;

typedef struct GlobalVars {
    char pad_00[0xF755];
    unsigned char unk_F755;         /* 0xF755 */
} GlobalVars;

extern GlobalVars *pGV;
extern int G_levelId;
extern void GadgetBot_PlaceBotsAroundPlayer__Fb(int all);

void GadgetBot_PostReset__FP8MobyType(struct MobyType *type)
{
    if (pGV->unk_F755 && G_levelId != 15)
        GadgetBot_PlaceBotsAroundPlayer__Fb(0);
}
