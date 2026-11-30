#include <MSL/ansi_fp.h>
#include <MSL/cfloat>
#include <MSL/climits>
#include <MSL/cmath>
#include <MSL/ctype.h>
#include <MSL/lconv.h>
#include <MSL/locale.h>
#include <MSL/stddef.h>
#include <MSL/stdio.h>
#include <MSL/string.h>

enum justification_options {
    left_justification,
    right_justification,
    zero_fill
};

enum sign_options { only_minus, sign_always, space_holder };

enum argument_options {
    normal_argument,
    char_argument,
    short_argument,
    long_argument,
    long_long_argument,
    wchar_argument,
    intmax_argument,
    size_t_argument,
    ptrdiff_argument,
    long_double_argument,
};

#define TARGET_FLOAT_BITS 64
#define TARGET_FLOAT_BYTES (TARGET_FLOAT_BITS / 8)

#ifndef TARGET_FLOAT_MAX_EXP
#define TARGET_FLOAT_MAX_EXP LDBL_MAX_EXP
#endif

#define TARGET_FLOAT_MANT_BITS 52
#define TARGET_FLOAT_MANT_BYTES (TARGET_FLOAT_MANT_BITS / 4)
#define TARGET_FLOAT_EXP_BITS (TARGET_FLOAT_BITS - TARGET_FLOAT_MANT_BITS - 1)

#define CONVERSION_BUFF_SIZE 512
#define CONVERSION_MAX 509
#define BAD_CONVERSION 0xFF

typedef struct {
    unsigned char justification_options;
    unsigned char sign_options;
    unsigned char precision_specified;
    unsigned char alternate_form;
    unsigned char argument_options;
    unsigned char conversion_char;
    int field_width;
    int precision;
} print_format;

#define MAX_SIG_DIG 32

static const char* parse_format(const char* format_string, va_list* arg,
                                print_format* format) {
    print_format f;
    const char* s = format_string;
    int c;
    int flag_found;

    f.justification_options = right_justification;
    f.sign_options = only_minus;
    f.precision_specified = NULL;
    f.alternate_form = NULL;
    f.argument_options = normal_argument;
    f.field_width = NULL;
    f.precision = NULL;

    if ((c = *++s) == '%') {
        f.conversion_char = c;
        *format = f;
        return ((const char*)s + 1);
    }

    for (;;) {
        flag_found = TRUE;
        switch (c) {
        case '-':
            f.justification_options = left_justification;
            break;
        case '+':
            f.sign_options = sign_always;
            break;

        case ' ':
            if (f.sign_options != sign_always) {
                f.sign_options = space_holder;
            }
            break;

        case '#':
            f.alternate_form = TRUE;
            break;

        case '0':
            if (f.justification_options != left_justification) {
                f.justification_options = zero_fill;
            }
            break;

        default:
            flag_found = FALSE;
            break;
        }

        if (flag_found) {
            c = *++s;
        } else {
            break;
        }
    }

    if (c == '*') {
        if ((f.field_width = va_arg(*arg, int)) < 0) {
            f.justification_options = left_justification;
            f.field_width = -f.field_width;
        }
        c = *++s;
    } else {
        while (isdigit(c)) {
            f.field_width = (f.field_width * 10) + (c - '0');
            c = *++s;
        }
    }

    if (f.field_width > CONVERSION_MAX) {
        f.conversion_char = BAD_CONVERSION;
        *format = f;
        return ((const char*)s + 1);
    }

    if (c == '.') {
        f.precision_specified = TRUE;

        if ((c = *++s) == '*') {
            if ((f.precision = va_arg(*arg, int)) < 0) {
                f.precision_specified = FALSE;
            }
            c = *++s;
        } else {
            while (isdigit(c)) {
                f.precision = (f.precision * 10) + (c - '0');
                c = *++s;
            }
        }
    }
    flag_found = TRUE;

    switch (c) {
    case 'h':
        f.argument_options = short_argument;
        if (s[1] == 'h') {
            f.argument_options = char_argument;
            c = *++s;
        }
        break;
    case 'l':
        f.argument_options = long_argument;
        if (s[1] == 'l') {
            f.argument_options = long_long_argument;
            c = *++s;
        }
        break;
    case 'L':
        f.argument_options = long_double_argument;
        break;
    case 'j':
        f.argument_options = intmax_argument;
        break;
    case 't':
        f.argument_options = ptrdiff_argument;
        break;
    case 'z':
        f.argument_options = size_t_argument;
        break;
    default:
        flag_found = FALSE;
        break;
    }

    if (flag_found) {
        c = *++s;
    }

    f.conversion_char = c;
    switch (c) {
    case 'd':
    case 'i':
    case 'u':
    case 'o':
    case 'x':
    case 'X': {
        if (f.argument_options == long_double_argument) {
            f.conversion_char = BAD_CONVERSION;
            break;
        }
    }
        if (!f.precision_specified) {
            f.precision = 1;
        } else if (f.justification_options == zero_fill) {
            f.justification_options = right_justification;
        }
        break;

    case 'f':
    case 'F': {
        if (f.argument_options == short_argument ||
            f.argument_options == intmax_argument ||
            f.argument_options == size_t_argument ||
            f.argument_options == ptrdiff_argument ||
            f.argument_options == long_long_argument) {
            f.conversion_char = BAD_CONVERSION;
            break;
        }
    }
        if (!f.precision_specified) {
            f.precision = 6;
        }
        break;

    case 'a':
    case 'A':
        if (!f.precision_specified) {
            f.precision = TARGET_FLOAT_MANT_BYTES;
        }
        if (f.argument_options == short_argument ||
            f.argument_options == intmax_argument ||
            f.argument_options == size_t_argument ||
            f.argument_options == ptrdiff_argument ||
            f.argument_options == long_long_argument ||
            f.argument_options == char_argument) {
            f.conversion_char = BAD_CONVERSION;
        }
        break;

    case 'g':
    case 'G':
        if (!f.precision) {
            f.precision = 1;
        }

    case 'e':
    case 'E':
        if (f.argument_options == short_argument ||
            f.argument_options == intmax_argument ||
            f.argument_options == size_t_argument ||
            f.argument_options == ptrdiff_argument ||
            f.argument_options == long_long_argument ||
            f.argument_options == char_argument) {
            f.conversion_char = BAD_CONVERSION;
            break;
        }

        if (!f.precision_specified) {
            f.precision = 6;
        }
        break;

    case 'p':
        f.conversion_char = 'x';
        f.alternate_form = 1;
        f.argument_options = long_argument;
        f.precision = 8;
        break;

    case 'c':
        if (f.argument_options == long_argument) {
            f.argument_options = wchar_argument;
        } else if (f.precision_specified ||
                   f.argument_options != normal_argument) {
            f.conversion_char = BAD_CONVERSION;
        }
        break;

    case 's':
        if (f.argument_options == long_argument) {
            f.argument_options = wchar_argument;
        } else if (f.argument_options != normal_argument) {
            f.conversion_char = BAD_CONVERSION;
        }
        break;

    case 'n':
        if (f.argument_options == long_double_argument) {
            f.conversion_char = BAD_CONVERSION;
        }
        break;

    default:
        f.conversion_char = BAD_CONVERSION;
        break;
    }

    *format = f;
    return ((const char*)s + 1);
}

static char* long2str(long num, char* buff, print_format format) {
    unsigned long unsigned_num, base;
    char* p;
    int n, digits;
    int minus = 0;

    unsigned_num = num;
    p = buff;

    *--p = 0;
    digits = 0;

    if (!num && !format.precision &&
        !(format.alternate_form && format.conversion_char == 'o')) {
        return p;
    }

    switch (format.conversion_char) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            if (num != 0x8000000000000000L) {
                unsigned_num = -num;
            }
            minus = 1;
        }
        break;

    case 'o':
        base = 8;
        format.sign_options = only_minus;
        break;

    case 'u':
        base = 10;
        format.sign_options = only_minus;
        break;

    case 'x':
    case 'X':
        base = 16;
        format.sign_options = only_minus;
        break;
    }

    do {
        n = unsigned_num % base;
        unsigned_num /= base;

        if (n < 10) {
            n += '0';
        } else {
            n -= 10;
            if (format.conversion_char == 'x') {
                n += 'a';
            } else {
                n += 'A';
            }
        }

        *--p = n;
        ++digits;

    } while (unsigned_num != NULL);

    if (base == 8 && format.alternate_form && *p != '0') {
        *--p = '0';
        ++digits;
    }

    if (format.justification_options == zero_fill) {
        format.precision = format.field_width;

        if (minus || format.sign_options != only_minus) {
            --format.precision;
        }

        if (base == 16 && format.alternate_form) {
            format.precision -= 2;
        }
    }

    if (buff - p + format.precision > 509) {
        return NULL;
    }
    while (digits < format.precision) {
        *--p = '0';
        ++digits;
    }

    if (base == 16 && format.alternate_form) {
        *--p = format.conversion_char;
        *--p = '0';
    }

    if (minus) {
        *--p = '-';
    } else if (format.sign_options == sign_always) {
        *--p = '+';
    } else if (format.sign_options == space_holder) {
        *--p = ' ';
    }

    return p;
}

static char* longlong2str(long long num, char* buff, print_format format) {
    unsigned long long unsigned_num, base;
    char* p;
    int n, digits;
    int minus = 0;

    unsigned_num = num;
    p = buff;

    *--p = 0;
    digits = 0;

    if (!num && !format.precision &&
        !(format.alternate_form && format.conversion_char == 'o')) {
        return p;
    }

    switch (format.conversion_char) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            if (num != 0x8000000000000000LL) {
                unsigned_num = -num;
            }
            minus = 1;
        }
        break;

    case 'o':
        base = 8;
        format.sign_options = only_minus;
        break;

    case 'u':
        base = 10;
        format.sign_options = only_minus;
        break;

    case 'x':
    case 'X':
        base = 16;
        format.sign_options = only_minus;
        break;
    }

    do {
        n = unsigned_num % base;
        unsigned_num /= base;

        if (n < 10) {
            n += '0';
        } else {
            n -= 10;
            if (format.conversion_char == 'x') {
                n += 'a';
            } else {
                n += 'A';
            }
        }
        *--p = n;
        ++digits;

    } while (unsigned_num != NULL);

    if (base == 8 && format.alternate_form && *p != '0') {
        *--p = '0';
        ++digits;
    }

    if (format.justification_options == zero_fill) {
        format.precision = format.field_width;

        if (minus || format.sign_options != only_minus) {
            --format.precision;
        }

        if (base == 16 && format.alternate_form) {
            format.precision -= 2;
        }
    }

    if (buff - p + format.precision > 509) {
        return NULL;
    }

    while (digits < format.precision) {
        *--p = '0';
        ++digits;
    }

    if (base == 16 && format.alternate_form) {
        *--p = format.conversion_char;
        *--p = '0';
    }

    if (minus) {
        *--p = '-';
    } else if (format.sign_options == sign_always) {
        *--p = '+';
    } else if (format.sign_options == space_holder) {
        *--p = ' ';
    }

    return p;
}

static char* double2hex(long double num, char* buff, print_format format) {
    char* p;
    u8* q;
    u8 working_byte;
    long double ld;
    int expbits, expmask;
    u32 snum;
    s32 exp;
    print_format exp_format;
    int hex_precision;
    int mantissa_bit;
    decform form;
    decimal dec;
    int radix_marker;

    radix_marker = *(u8*)__lconv.decimal_point;
    p = buff;
    ld = num;

    if (format.precision > 509) {
        return NULL;
    }
    form.style = FLOATDECIMAL;
    form.digits = MAX_SIG_DIG;
    __num2dec(&form, num, &dec);

    switch (*dec.sig.text) {
    case '0':
        dec.exp = 0;
        break;
    case 'I':
        if (dec.sgn) {
            p = buff - 5;
            if (format.conversion_char == 'A') {
                strcpy(p, "-INF");
            } else {
                strcpy(p, "-inf");
            }
        } else {
            p = buff - 4;
            if (format.conversion_char == 'A') {
                strcpy(p, "INF");
            } else {
                strcpy(p, "inf");
            }
        }
        return p;

    case 'N':
        if (dec.sgn) {
            p = buff - 5;
            if (format.conversion_char == 'A') {
                strcpy(p, "-NAN");
            } else {
                strcpy(p, "-nan");
            }
        } else {
            p = buff - 4;
            if (format.conversion_char == 'A') {
                strcpy(p, "NAN");
            } else {
                strcpy(p, "nan");
            }
        }
        return p;
    }

    exp_format.justification_options = right_justification;
    exp_format.sign_options = sign_always;
    exp_format.precision_specified = 0;
    exp_format.alternate_form = 0;
    exp_format.argument_options = normal_argument;
    exp_format.field_width = 0;
    exp_format.precision = 1;
    exp_format.conversion_char = 'd';

    expbits = TARGET_FLOAT_EXP_BITS;
    expmask = (LDBL_MAX_EXP * 2) - 1;

    snum = ((u8*)&num)[0] << 25;
    snum |= ((u8*)&num)[1] << 17;
    snum = (snum >> (32 - expbits)) & expmask;
    if (snum != NULL) {
        exp = snum - (TARGET_FLOAT_MAX_EXP - 1);
    } else {
        exp = NULL;
    }

    p = long2str(exp, buff, exp_format);
    if (format.conversion_char == 'a') {
        *--p = 'p';
    } else {
        *--p = 'P';
    }
    q = (u8*)&num;

    mantissa_bit = (1 + expbits + format.precision * 4) - 1;
    for (hex_precision = format.precision; hex_precision >= 1;
         hex_precision--) {
        if (mantissa_bit < TARGET_FLOAT_BITS) {
            int mantissa_byte;

            mantissa_byte = mantissa_bit >> 3;
            working_byte = (*(q + mantissa_byte)) >> (7 - (mantissa_bit & 7));

            if ((mantissa_bit & ~7) != ((mantissa_bit - 4) & ~7)) {
                working_byte |= ((*(q + (mantissa_byte - 1))) << 8) >>
                                (7 - ((mantissa_bit) & 7));
            }

            if ((working_byte &= 0xF) < 10) {
                working_byte += '0';
            } else {
                if (format.conversion_char == 'a') {
                    working_byte += 'a' - 10;
                } else {
                    working_byte += 'A' - 10;
                }
            }
        } else {
            working_byte = '0';
        }

        *--p = working_byte;
        mantissa_bit -= 4;
    }

    if (format.precision || format.alternate_form) {
        *--p = radix_marker;
    }
    if (fabs(ld)) {
        *--p = '1';
    } else {
        *--p = '0';
    }

    if (format.conversion_char == 'a') {
        *--p = 'x';
    } else {
        *--p = 'X';
    }
    *--p = '0';

    if (dec.sgn) {
        *--p = '-';
    } else if (format.sign_options == sign_always) {
        *--p = '+';
    } else if (format.sign_options == space_holder) {
        *--p = ' ';
    }

    return p;
}

static void round_decimal(decimal* dec, int new_length) {
    char c;
    char* p;
    int carry;

    if (new_length < 0) {
    return_zero:
        dec->exp = NULL;
        dec->sig.length = 1;
        *dec->sig.text = '0';
        return;
    }

    if (new_length >= dec->sig.length) {
        return;
    }

    p = (char*)dec->sig.text + new_length + 1;
    c = *--p - '0';

    if (c == 5) {
        char* q = &((char*)dec->sig.text)[dec->sig.length];
        while (--q > p && *q == '0') {
            ;
        }
        carry = (q == p) ? p[-1] & 1 : 1;
    } else {
        carry = (c > 5);
    }

    while (new_length) {
        c = *--p - '0' + carry;
        if ((carry = (c > 9)) != NULL || c == NULL) {
            --new_length;
        } else {
            *p = c + '0';
            break;
        }
    }

    if (carry) {
        dec->exp += 1;
        dec->sig.length = 1;
        *dec->sig.text = '1';
        return;
    } else if (new_length == NULL) {
        goto return_zero;
    }
    dec->sig.length = new_length;
    return;
}

static int __pformatter(void* (*WriteProc)(void*, const char*, size_t),
                        void* WriteProcArg, const char* format_str, va_list arg,
                        int is_secure) {
    int num_chars, chars_written, field_width;
    const char* format_ptr;
    const char* curr_format;
    print_format format;
    s32 long_num;
    long long long_long_num;
    long double long_double_num;
    char buff[CONVERSION_BUFF_SIZE];
    char* buff_ptr;
    char* string_end;
    char fill_char = ' ';

    format_ptr = format_str;
    chars_written = NULL;

    while (*format_ptr) {
        if (!(curr_format = strchr(format_ptr, '%'))) {
            num_chars = strlen(format_ptr);
            chars_written += num_chars;
            if (num_chars &&
                !(*WriteProc)(WriteProcArg, format_ptr, num_chars)) {
                return -1;
            }
            break;
        }

        num_chars = curr_format - format_ptr;
        chars_written += num_chars;

        if (num_chars && !(*WriteProc)(WriteProcArg, format_ptr, num_chars)) {
            return -1;
        }

        format_ptr = curr_format;
    }

    return chars_written;
}

void* __FileWrite(void* File, const char* Buffer, size_t NumChars) {
    return (__fwrite(Buffer, 1, NumChars, (FILE*)File) == NumChars ? File : 0);
}

void* __StringWrite(void* osc, const char* Buffer, size_t NumChars) {
    size_t CharsToBeWritten;
    void* MemCpyResult;
    __OutStrCtrl* Oscp = (__OutStrCtrl*)osc;

    CharsToBeWritten = ((Oscp->CharsWritten + NumChars) <= Oscp->MaxCharCount)
                           ? NumChars
                           : Oscp->MaxCharCount - Oscp->CharsWritten;
    MemCpyResult = (void*)memcpy(Oscp->CharStr + Oscp->CharsWritten, Buffer,
                                 CharsToBeWritten);
    Oscp->CharsWritten += CharsToBeWritten;

    return ((void*)1);
}

int printf(const char* format, ...) {
    int result;
    if (fwide(stdout, -1) >= 0) {
        return -1;
    }
    {
        va_list args;
        va_start(args, format);
        result = __pformatter(&__FileWrite, (void*)stdout, format, args, FALSE);
        va_end(args);
    }
    return result;
}

int vprintf(const char* format, va_list arg) {
    int retval;
    if (fwide(stdout, -1) >= 0) {
        return -1;
    }
    retval = __pformatter(&__FileWrite, (void*)stdout, format, arg, FALSE);
    return retval;
}

int vsnprintf(char* s, size_t n, const char* format, va_list arg) {
    int end;
    __OutStrCtrl osc;

    osc.CharStr = s;
    osc.MaxCharCount = n;
    osc.CharsWritten = 0;

    end = __pformatter(&__StringWrite, &osc, format, arg, FALSE);

    if (s) {
        if (end < n) {
            s[end] = '\0';
        } else {
            if (n > 0) {
                s[n - 1] = '\0';
            }
        }
    }
    return end;
}

int vsprintf(char* s, const char* format, va_list arg) {
    return vsnprintf(s, ULONG_MAX, format, arg);
}

int snprintf(char* s, size_t n, const char* format, ...) {
    {
        int retval;
        va_list args;

        va_start(args, format);
        retval = vsnprintf(s, n, format, args);
        va_end(args);

        return retval;
    }
}

int sprintf(char* s, const char* format, ...) {
    {
        int retval;
        va_list args;

        va_start(args, format);
        retval = vsnprintf(s, ULONG_MAX, format, args);
        va_end(args);

        return retval;
    }
}
