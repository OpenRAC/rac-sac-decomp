struct ShrapnelConfig {
    float duration;
    float interval;
};

struct ShrapnelTroupe {
    unsigned char reserved_00[0x1C];
    const struct ShrapnelConfig *config;
    unsigned char reserved_20[0xC];
    float inverse_duration;
    float interval_count;
};

void LWSHRAPNEL_RefreshTroupe__FP17LWSHRAPNEL_TroupePC17LWSHRAPNEL_Config(
    struct ShrapnelTroupe *troupe, const struct ShrapnelConfig *config)
{
    float duration = config->duration;

    troupe->config = config;
    troupe->inverse_duration = 1.0f / duration;
    troupe->interval_count = duration / config->interval;
}
