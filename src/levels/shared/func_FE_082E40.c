/* func_FE_082E40 -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fetches the default texture, downloads it to VRAM with a texture-state
 * packet and then sets the texture state for the packet.
 */

extern unsigned int D_FE_00226900;

extern void *GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(int index);
extern void aglPs2VramDownloadTexturePATH2__FP13sceVif1PacketR10AgxTextureRUiT2(void *packet, void *texture, unsigned int *a, unsigned int *b);
extern void aglPs2RenderSetTextureState__FP13sceVif1PacketR10AgxTexture(void *packet, void *texture);

void func_FE_082E40(void *packet)
{
    unsigned int state[2];
    char *tex;

    tex = (char *)GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(0);
    state[0] = D_FE_00226900;
    state[1] = 0x000FFF00;
    aglPs2VramDownloadTexturePATH2__FP13sceVif1PacketR10AgxTextureRUiT2(packet, tex + 0x38, state, &state[1]);
    aglPs2RenderSetTextureState__FP13sceVif1PacketR10AgxTexture(packet, tex + 0x38);
}
