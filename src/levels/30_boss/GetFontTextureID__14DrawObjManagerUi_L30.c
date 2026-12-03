/* Read the font texture identifier at the requested index. */

struct DrawObjManager {
    unsigned char prefix[0x54FF8];
    unsigned int fontTextureIds[0];
};

extern struct DrawObjManager *D_L30_246C04;

unsigned int GetFontTextureID__14DrawObjManagerUi(unsigned int index)
{
    return D_L30_246C04->fontTextureIds[index];
}
