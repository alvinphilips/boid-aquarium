#pragma once

#include <cassert>

#ifndef _DEBUG
#   define IRIS_ASSERT(eval, msg) do { (void)sizeof(eval); } while (0)
#else
#   define IRIS_ASSERT(eval, msg) assert((eval) && msg)
#endif
