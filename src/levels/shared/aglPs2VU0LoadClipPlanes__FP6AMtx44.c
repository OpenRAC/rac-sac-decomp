/* aglPs2VU0LoadClipPlanes__FP6AMtx44 -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies three matrices of clip planes into the data memory of VU0.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx44 {
    u128 row[4];
} AMtx44;

#define VU0_DATA_CLIP_PLANES ((u128 *)0x11004000)

void aglPs2VU0LoadClipPlanes__FP6AMtx44(AMtx44 *planes)
{
    u128 *src = (u128 *)planes;
    u128 *dst = VU0_DATA_CLIP_PLANES;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        dst[i] = src[i];
    }
}
