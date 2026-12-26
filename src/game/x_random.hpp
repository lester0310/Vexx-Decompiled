#ifndef GAME_X_RANDOM_HPP
#define GAME_X_RANDOM_HPP
extern unsigned int s_LastRand;
extern "C" void x_srand(unsigned int seed);
int x_rand();
int x_irand(int lower, int upper);
float x_frand(float lower, float upper);
#endif
