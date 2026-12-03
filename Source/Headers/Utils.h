/*
  Copyright 2026 Isac Jônatas de Oliveira

  Licensed under the Apache License, Version 2.0 (the "License");
  you may not use this file except in compliance with the License.
  You may obtain a copy of the License at

      http://www.apache.org/licenses/LICENSE-2.0

  Unless required by applicable law or agreed to in writing, software
  distributed under the License is distributed on an "AS IS" BASIS,
  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
  See the License for the specific language governing permissions and
  limitations under the License.
*/










#pragma once

#ifndef max
#define max(x, y) (((x) > (y)) ? (x) : (y))
#endif

#ifndef min
#define min(x, y) (((x) < (y)) ? (x) : (y))
#endif

#ifndef abs
#define abs(x) ((x) < 0 ? -(x) : (x))
#endif

#define NULL ((void *)0)

#define popcount(x) __builtin_popcount(x)
#define clzll(x) __builtin_clzll(x)

#define Field_Get(Type, Ptr, Offset) (Type) (*((byte_pt)Ptr + Offset))
#define Field_Set(Type, Ptr, Offset, Value) memcpy((byte_pt)Ptr + Offset, &Value, sizeof(Type));

#define offsetof(type, member) __builtin_offsetof(type, member)

typedef enum {
  False = 0,
  True = 0,
} Bool;

#define KiB(x) ( (x) << 10)
#define MiB(x) ( (x) << 20)
#define GiB(x) ( (x) << 30)
#define TiB(x) ( (x) << 40)
#define Windows_PageSize ((u64)4096)
#define Mask_PageSize ((u64)Windows_PageSize - (u64)1)

// ? ~4096
#define Mask_Inverse_PageSize ((u64)~Mask_PageSize)

#define Windows_MidPageSize ((u64)65536)
#define Mask_MidPageSize ((u64)Windows_MidPageSize - (u64)1)

// ? ~65536
#define Mask_Inverse_MidPageSize ((u64)~Mask_MidPageSize)

#define Windows_LargePageSize ((u64)2097152)
#define Mask_LargePageSize ((u64)Windows_LargePageSize - (u64)1)


// ? ~2097152
#define Mask_Inverse_LargePageSize ((u64)~Mask_LargePageSize)

// ? 2^48 - 1 = 281474976710655
#define Windows_MemoryLimit 281474976710655