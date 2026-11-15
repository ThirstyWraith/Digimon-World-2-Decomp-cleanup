#ifndef COMMON_H
#define COMMON_H

#include "include_asm.h"

typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;

typedef float f32;
typedef double f64;

typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;

#ifndef NULL
#define NULL ((void *)0)

#define FALSE 0
#define TRUE 1

#define MIN(a, b) ((a) > (b) ? (b) : (a))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

// Factor must be a constant float
#define FIXED_MUL_7(value, factor) (((value) * (((int)(factor * 128 + 0.5f)))) / 128)

typedef enum DigimonType {
    DIGIMON_TYPE_DATA=0,
    DIGIMON_TYPE_VACCINE=1,
    DIGIMON_TYPE_VIRUS=2
} DigimonType;

#endif

#endif /* COMMON_H */
