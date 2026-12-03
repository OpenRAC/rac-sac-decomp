/* Read the font texture identifier at the requested index. */

struct DrawObjManager {
    unsigned char prefix[0x24388];
    unsigned int fontTextureIds[0];
};

extern struct DrawObjManager *D_L04_272D84;

unsigned int GetFontTextureID__14DrawObjManagerUi(unsigned int index)
{
    return D_L04_272D84->fontTextureIds[index];
}
