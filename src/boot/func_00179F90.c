/* func_00179F90 -- 104 bytes.
 *
 * A function of the boot executable at 0x00179F90; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Builds a light colour matrix by copying the three light colours and the ambient
 * colour into its rows.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

extern void func_001797A0(u128 *out, const u128 *in);

void func_00179F90(u128 *out, const u128 *color0, const u128 *color1, const u128 *color2,
                   const u128 *ambient)
{
    func_001797A0(&out[0], color0);
    func_001797A0(&out[1], color1);
    func_001797A0(&out[2], color2);
    func_001797A0(&out[3], ambient);
}
