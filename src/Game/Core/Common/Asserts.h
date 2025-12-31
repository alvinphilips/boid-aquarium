#pragma once

#ifndef IRIS_CORE_COMMON_ASSERTS_H
#define IRIS_CORE_COMMON_ASSERTS_H

#ifdef NO_ASSERTS
#define IRIS_ASSERT(msg) (0)
#else
#define IRIS_ASSERT(msg) assert(msg)
#endif

#endif