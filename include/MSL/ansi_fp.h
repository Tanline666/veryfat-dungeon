#ifndef MSL_ANSI_FP_H
#define MSL_ANSI_FP_H

#ifdef __cplusplus
extern "C" {
#endif

#define FLOATDECIMAL ((char)(0))
#define FIXEDDECIMAL ((char)(1))

typedef struct decimal {
    char sgn;
    char unused;
    short exp;
    struct {
        unsigned char length;
        unsigned char text[32];
        unsigned char unused;
    } sig;
} decimal;

typedef struct decform {
    char style;   //!< // at 0x0
    char unused;  //!< // at 0x1
    short digits; //!< // at 0x2
} decform;

void __num2dec(const decform* f, double x, decimal* d) __attribute__((nothrow));

#ifdef __cplusplus
}
#endif

#endif
