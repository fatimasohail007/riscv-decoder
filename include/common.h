#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// Required macro for bit extraction [cite: 1157, 894]
#define EXTRACT_BITS(val, high, low) \
    (((val) >> (low)) & ((1U << ((high) - (low) + 1)) - 1))

// Sign extension macro
#define SIGN_EXTEND(val, bit_width) \
    ((int32_t)(((val) ^ (1U << ((bit_width) - 1))) - (1U << ((bit_width) - 1))))

#endif // COMMON_H