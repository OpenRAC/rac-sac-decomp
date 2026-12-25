/* sceScfSetT10kConfig -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the eight configuration bytes that the settings getters read.
 */

typedef struct T10kConfig {
    unsigned char data[8];
} T10kConfig;

extern T10kConfig D_FE_0010C608;

void sceScfSetT10kConfig(T10kConfig *config)
{
    D_FE_0010C608 = *config;
}
