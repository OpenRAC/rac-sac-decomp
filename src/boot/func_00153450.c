signed char *func_00153450(signed char *string)
{
    signed char *character = string;

    if (*string != 0) {
        do {
            unsigned char code = *character;

            if ((unsigned int)(code - 'a') < 26)
                *character = code - ('a' - 'A');
            ++character;
        } while (*character != 0);
    }
    return string;
}
