/* Load__Q218Shader_GeoParticle28AglShaderProfile_GeoParticle -- 96 bytes. FE.REL 0x0EEAC0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x32; 3 of 24 words differ.
 * Allocation, constructor call, append and epilogue match. Only the
 * temporary used to build the vtable address differs: retail uses v1 for
 * the high half, low-half add and the store, while the compiled code uses
 * v0. Mismatch class is register allocation.
 *
 * Allocates a geometry particle shader, runs the base-shader constructor on
 * it, installs the shader's vtable pointer and appends the shader to the
 * profile's shader array.
 *
 * Reopen with the shader typed as a struct that has a real vtable member
 * and the profile array typed, or with evidence from a matched sibling
 * profile Load function showing how the vtable store is written there.
 */
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, void *pool, int align);
extern void __13AglShaderBase(void *self);
extern void Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(void *array, void **item);
extern unsigned char _vt$Q218Shader_GeoParticle21AglShader_GeoParticle[];

void Load__Q218Shader_GeoParticle28AglShaderProfile_GeoParticle(unsigned char *self)
{
    void *shader;
    void *item;
    void *vtbl;

    shader = _Alloc__6ApeMemUi10ApeMemPooli(0xC, 0, 0x10);
    __13AglShaderBase(shader);
    vtbl = _vt$Q218Shader_GeoParticle21AglShader_GeoParticle;
    *(void **)((unsigned char *)shader + 0x8) = vtbl;
    item = shader;
    Append__t9ApeTArray1ZP9AglShaderRCP9AglShader(self + 0x8, &item);
}
