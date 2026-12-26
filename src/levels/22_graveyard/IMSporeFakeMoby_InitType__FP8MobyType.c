/* IMSporeFakeMoby_InitType__FP8MobyType -- 24 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 */

typedef struct MobyType {
    int pad0;
    void *info;
    char pad[0x40];
    unsigned char flag;
} MobyType;

extern int g_imSporeInfo_L22_27D038;

void IMSporeFakeMoby_InitType__FP8MobyType(MobyType *type)
{
    type->info = &g_imSporeInfo_L22_27D038;
    type->flag = 1;
}
