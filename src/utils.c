#include "utils.h"


char *itoa(int32_t value, char *buf, uint8_t base)
{
    char tmp[12];
    int  i = 0;
    int  neg = 0;
    char *p = buf;

    if (base < 2 || base > 16) { buf[0] = '\0'; return buf; }

    /* Handle negative numbers — careful with INT32_MIN (no positive equivalent) */
    if (value < 0 && base == 10) {
        neg = 1;
        /* unsigned conversion avoids signed overflow on INT32_MIN */
        uint32_t uv = (uint32_t)(-(value + 1)) + 1U;
        value = (int32_t)uv;
    }

    /* Handle zero explicitly — the loop below produces nothing for 0 */
    if (value == 0) {
        *p++ = '0';
        *p   = '\0';
        return buf;
    }

    /* Extract digits in reverse */
    uint32_t uval = (uint32_t)value;
    while (uval > 0) {
        uint32_t d = uval % base;
        tmp[i++] = (d < 10) ? (char)('0' + d) : (char)('A' + d - 10);
        uval /= base;
    }

    if (neg) *p++ = '-';

    /* Copy reversed digits into buf */
    while (i > 0) *p++ = tmp[--i];
    *p = '\0';
    return buf;
}
