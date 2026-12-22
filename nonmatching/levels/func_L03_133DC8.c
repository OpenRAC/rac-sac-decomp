/* func_L03_133DC8 -- 124 bytes. LEVEL3.REL:0x133DC8 (5 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * unresolved external symbol(s): func_L03_1333E0, func_L03_1339E0,
 * func_L03_133BD8 retail data targets in this body: none add a SRC.map, or
 * name the symbol func_/D_<offset>.
 *
 * Ported from src/levels/01_pokitaru/LEVEL_01_1CF650.c; the two bodies are
 * identical byte for byte.
 *
 * Reopen by recovering the source form of the body: the port keeps the
 * donor's order of the data references and the donor's types, and the retail
 * body differs there.
 */

extern int func_L03_1339E0(void);
extern int func_L03_1333E0(void);
extern int func_L03_133BD8(void);

int func_L03_133DC8(char *object)
{
    switch (*(int *)(object + 0x40)) {
    case 0:
        return func_L03_1339E0();
    case 1:
        return func_L03_1333E0();
    case 2:
    case 3:
    case 4:
        return func_L03_133BD8();
    }
    return 0;
}
