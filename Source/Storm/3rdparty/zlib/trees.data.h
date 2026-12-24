#pragma once

#include "Source/D2Headers/d2_platform.h"
#include "Source/Storm/Storm.h"

// Forward declarations (used only by pointer here)
struct D2ZlibExtraLBitsBlOrderStrc;

// Forward declarations
struct ct_data;

extern D2ZlibExtraLBitsBlOrderStrc gZlibExtraLBitsBlOrder;
extern int extra_dbits[30];
extern int extra_blbits[19];
extern ct_data static_ltree[288];
extern ct_data static_dtree[30];
extern uint8_t _dist_code[512];
extern uint8_t _length_code[256];
