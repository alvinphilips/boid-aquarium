#pragma once

#ifndef IRIS_CORE_ASSERTS_H
#define IRIS_CORE_ASSERTS_H

#include <cassert>

#ifndef _DEBUG
#define IRIS_ASSERT(eval, msg) do { (void)sizeof(eval); } while (0)
#else
#define IRIS_ASSERT(eval, msg) assert((eval) && msg)
#endif

#endif