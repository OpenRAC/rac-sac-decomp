/* Serialize__Q217Shader_ScreenWarp27AglShaderProfile_ScreenWarpP11AglMaterialRQ33IFF8Material6Header -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads nothing from the file: this material shader has no loader yet. The first call writes that to the
 * log, later calls do nothing. Returns 0.
 *
 * The object of the log class holds no data; the retail frame has a place for it that no instruction uses.
 */

class ApeLog {
public:
    ~ApeLog() {}

    static void Printf(const char *format, ...);
};

extern "C" {
/* 1 after the first call. */
extern signed char D_FE_002569A9;
extern const char D_FE_00135148[];     /* "%s(%d) : ***NOT CODED*** %s\n" */
extern const char D_FE_00136E90[];    /* "AGL/Shaders/ScreenWarp/aglShaderScreenWarp.cpp" */
/* The name of this function. */
extern const char D_FE_00136EC0[];
}

extern "C" int Serialize__Q217Shader_ScreenWarp27AglShaderProfile_ScreenWarpP11AglMaterialRQ33IFF8Material6Header(void)
{
    if (D_FE_002569A9) {
        return 0;
    }
    D_FE_002569A9 = 1;

    ApeLog log;
    log.Printf(D_FE_00135148, D_FE_00136E90, 80, D_FE_00136EC0);
    return 0;
}
