#pragma once

#include "Mem.c"

#include "../Headers/Types.h"
#include "../Headers/Utils.h"
#include <stdio.h>

#define Arena_Min_Size 4096

typedef __attribute__((aligned(8))) struct {
  u8 Current_Bucket;

  byte_pt Read_Offset;
  byte_pt Write_Offset;
  byte_pt End_Offset;
  byte_pt *Buckets;
  Arena_Struct **Arenas;
} Stack_Structure;


Stack_Structure *Stack_Init() {
  Arena_Struct *base = Arena_Init(KiB(8), 0, False, False);

  if (!base)
    return NULL;

  Stack_Structure *Stack = (Stack_Structure *)Arena_Alloc(base, sizeof(Stack_Structure));

  Stack->Arenas  = Arena_Alloc(base, sizeof(*Stack->Arenas) * 36);
  Stack->Buckets = Arena_Alloc(base, sizeof(*Stack->Buckets) * 36);

  if (!Stack->Arenas || !Stack->Buckets)
    return NULL;
  for (u8 x = 1; x < 40; x++) {
    Stack->Arenas[x]  = NULL;
    Stack->Buckets[x] = NULL;
  }

  Stack->Arenas[0] = base;
  Stack->Buckets[0] = Arena_Alloc(base, KiB(4));

  if (!(Stack->Buckets[0]))
    return NULL;

  Stack->Write_Offset = Stack->Buckets[0];
  Stack->Read_Offset = Stack->Buckets[0];
  Stack->End_Offset = Stack->Buckets[0] + 4096;

  return Stack;
}

u16 GPICA_DURA = 0;

non_return Stack_Alloc(Stack_Structure *Stack, u64 Value) {
  if (Stack->Write_Offset < Stack->End_Offset) {
    Field_Set(u64, Stack->Write_Offset, 0, Value)
    Stack->Write_Offset += 8;
    return;
  }

  if (Stack->Current_Bucket >=36){
    GPICA_DURA += 1;
    return;}
  
    
  Arena_Struct *base = Arena_Init(KiB(4) << (Stack->Current_Bucket + 1), 0, False, False);
    
  if (!base)
    return;

  Stack->Arenas[Stack->Current_Bucket + 1] = base;
  Stack->Buckets[Stack->Current_Bucket + 1] = Arena_Alloc(base, KiB(4) << (Stack->Current_Bucket + 1));

  if (!(Stack->Buckets[Stack->Current_Bucket]))
    return;

  Stack->Current_Bucket += 1;

  Stack->Write_Offset = Stack->Buckets[Stack->Current_Bucket];
  Stack->Read_Offset = Stack->Buckets[Stack->Current_Bucket];
  Stack->End_Offset = Stack->Buckets[Stack->Current_Bucket] + (4096 << Stack->Current_Bucket);

  Field_Set(u64, Stack->Write_Offset, 0, Value)
  Stack->Write_Offset += 8;
}

u64 Stack_Pop(Stack_Structure *Stack) {
  if (Stack->Write_Offset - 8 >= Stack->Buckets[Stack->Current_Bucket]) {  
    Stack->Write_Offset -= 8;
    return Field_Get(u64, Stack->Write_Offset, 0);
  }

  if (Stack->Current_Bucket == 0)
    return 0;

  Arena_End(&Stack->Arenas[Stack->Current_Bucket]);

  Stack->Current_Bucket -= 1;
  Stack->Write_Offset = Stack->Buckets[Stack->Current_Bucket];
  Stack->Read_Offset = Stack->Buckets[Stack->Current_Bucket];
  Stack->End_Offset = Stack->Buckets[Stack->Current_Bucket] + (4096 << Stack->Current_Bucket);

  Stack->Write_Offset -= 8;
  return Field_Get(u64, Stack->Write_Offset, 0);
}
