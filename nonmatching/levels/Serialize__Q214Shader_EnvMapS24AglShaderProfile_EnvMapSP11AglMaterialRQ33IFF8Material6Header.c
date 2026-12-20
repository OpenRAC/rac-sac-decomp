/* Serialize__Q214Shader_EnvMapS24AglShaderProfile_EnvMapSP11AglMaterialRQ33IFF8Material6Header -- 76 bytes. FE.REL 0x0BEB20 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x4; 5 of 19 words differ.
 * Retail reserves a larger stack frame (twice the size) with the return
 * address saved at a higher slot for the same logger call, while the
 * attempt uses the smaller frame; the epilogue ordering of the result clear
 * and return-address restore shifts accordingly. Stack frame size.
 *
 * Logs a one-time serialization diagnostic through the four-argument logger
 * call and returns zero.
 *
 * Reopen with the logger's real prototype and argument types known (the
 * extra frame suggests a larger outgoing-argument or varargs area, perhaps
 * a double or different arity), or by finding why the sibling serializer
 * uses the smaller frame while this one does not.
 */
struct ApeLog;
struct AglShaderProfile;
struct AglMaterial;
struct IffMaterialHeader;

extern signed char D_FE_00251C39;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00136A30[];
extern const char D_FE_00136A60[];
extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);

int Serialize__Q214Shader_EnvMapS24AglShaderProfile_EnvMapSP11AglMaterialRQ33IFF8Material6Header(
    struct AglShaderProfile *profile, struct AglMaterial *material, struct IffMaterialHeader *header)
{
    if (!D_FE_00251C39) {
        D_FE_00251C39 = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00136A30, 0x2C, D_FE_00136A60);
    }
    return 0;
}
