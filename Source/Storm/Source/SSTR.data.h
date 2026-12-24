#pragma once

#include "Source/D2Headers/d2_platform.h"

// UTF-8 lead byte mark by sequence length (0,0,C0,E0,F0,F8,FC); split from gaUTF8ByteCountTable, read by the SSTR UTF-8 encoder
extern int gaUTF8LeadByteMarks[8];
