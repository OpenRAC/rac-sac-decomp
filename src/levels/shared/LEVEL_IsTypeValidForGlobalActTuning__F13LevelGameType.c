int LEVEL_IsTypeValidForGlobalActTuning__F13LevelGameType(unsigned int type)
{
    int valid = 0;
    if (type < 2 || type == 3 || type == 2)
        valid = 1;
    return valid;
}
