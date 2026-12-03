/* Read the font texture identifier at the requested index. */

struct DrawObjManager {
    unsigned char prefix[0x4D678];
    unsigned int fontTextureIds[0];
};

extern struct DrawObjManager *D_L29_267B04;

unsigned int GetFontTextureID__14DrawObjManagerUi(unsigned int index)
{
    return D_L29_267B04->fontTextureIds[index];
}
