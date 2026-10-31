#ifndef PERMUTER_HINTS_H
#define PERMUTER_HINTS_H

// Zero-cost Haifa scheduling fences for SN Systems ProDG GCC 2.95
#define LAUNDER(x) __asm__ ("" : "+r"(x))
#define FENCE()    __asm__ ("")

// Alternative variable sequence hooks
#define ALIGN_REG(reg, var) register typeof(var) reg##_var __asm__(#reg) = (var)

#endif // PERMUTER_HINTS_H
