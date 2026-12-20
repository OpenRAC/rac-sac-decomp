/* _BeginRender__3Agl -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a frame: initializes the graphics layer when its flag bit is clear,
 * logs the first frame once, then begins the PS2 frame and sets up the
 * initial render state.
 */

extern unsigned long long D_FE_00226958;
extern signed char D_FE_00226509;
extern char D_FE_00129BB8[];
extern char D_FE_0012B0E8[];
extern char D_FE_0012B490[];

extern void _Initialize__3Agl(void);
extern void Printf__6ApeLogPCce();
extern void aglPs2BeginFrame__Fb(int begin);
extern void func_FE_082E40(unsigned int state);

void _BeginRender__3Agl(void)
{
    if (!(D_FE_00226958 & 0x1000000000ULL)) {
        _Initialize__3Agl();
    }
    if (!D_FE_00226509) {
        D_FE_00226509 = 1;
        Printf__6ApeLogPCce(D_FE_00129BB8, D_FE_0012B0E8, 0x5B1, D_FE_0012B490);
    }
    aglPs2BeginFrame__Fb(0);
    func_FE_082E40(0x70000010);
}
