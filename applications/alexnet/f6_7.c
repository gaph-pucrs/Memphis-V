// fc6, PE 7: output neurons 3584..4095, on pool5 row by row from j5; sends them to every f7

#define FC_LAYER 6
#define PE       7
#define SOURCES  j5
#define TARGETS  f7_0, f7_1, f7_2, f7_3

#include "./params/fc6_7_weight.h"
#include "./params/fc6_7_bias.h"

#include "./fc_pe.h"
