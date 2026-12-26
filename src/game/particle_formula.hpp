#ifndef GAME_PARTICLE_FORMULA_HPP
#define GAME_PARTICLE_FORMULA_HPP

// The formulas of the particle definitions as functions. particle_formula_table.cpp holds them, particle_formula.cpp looks them up.
typedef float (*FormulaFunction)();

struct FormulaTableEntry {
    const char* formula;
    FormulaFunction function;
};
extern const FormulaTableEntry g_FormulaTable[] __asm__("ParticleFormulaTable");

#endif
