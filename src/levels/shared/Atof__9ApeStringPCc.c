/* Parse the string and convert the result to single precision. */

extern double atof(const char *text);
extern float dptofp(double value);

float Atof__9ApeStringPCc(const char *text)
{
    return dptofp(atof(text));
}
