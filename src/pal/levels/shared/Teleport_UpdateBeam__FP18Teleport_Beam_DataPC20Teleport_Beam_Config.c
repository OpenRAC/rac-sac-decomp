/* Teleport_UpdateBeam__FP18Teleport_Beam_DataPC20Teleport_Beam_Config -- 116 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Advances the timer of a teleport beam by one frame; each time the configured
 * interval has passed it restarts the timer and refreshes the beam.
 */

typedef struct Teleport_Beam_Data {
    char pad_00[0x28];
    float timer;                /* 0x28 */
} Teleport_Beam_Data;

typedef struct Teleport_Beam_Config {
    int unk_00;                 /* 0x00 */
    float interval;             /* 0x04 */
    char pad_08[0xC];
    unsigned char enabled;      /* 0x14 */
} Teleport_Beam_Config;

extern void func_L01_12D168(Teleport_Beam_Data *data, const Teleport_Beam_Config *config);
extern void func_L01_12D1C8(Teleport_Beam_Data *data, const Teleport_Beam_Config *config);

void Teleport_UpdateBeam__FP18Teleport_Beam_DataPC20Teleport_Beam_Config(Teleport_Beam_Data *data,
                                                                         const Teleport_Beam_Config *config)
{
    data->timer += 1.0f / 25.0f;
    if (data->timer >= config->interval) {
        data->timer = 0.0f;
        func_L01_12D168(data, config);
        if (config->enabled) {
            func_L01_12D1C8(data, config);
        }
    }
}
