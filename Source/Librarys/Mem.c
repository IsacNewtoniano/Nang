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

#include <stdio.h>
#pragma once

#include <windows.h>

#include "../Headers/Types.h"
#include "../Headers/Structs.h"
#include "../Headers/Utils.h"


typedef __attribute__((aligned(8))) struct {
  byte_pt Init;
  byte_pt End;

  byte_pt Offset;
  byte_pt Commited;

  u64 EAlloc_Size;

  Bool Mid_Page;
  Bool Large_Page;
} Arena_Struct;

Arena_Struct *Arena_Init(u64 Alloc_Size, u64 EAlloc_Size, Bool Allow_MidPage, Bool Allow_LargePage) {
  if (EAlloc_Size > MiB(512))
    return NULL;
  if (Alloc_Size > Windows_MemoryLimit)
    return NULL;

  if (EAlloc_Size <= Alloc_Size)
    EAlloc_Size = 1;

  generic_pt base;

  u64 Round_Size;
  u64 Round_ESize;
  u64 Commit_Size;

  Bool Large_Page = False;
  Bool Mid_Page   = False;

  Bool Large_Page_Condition = (Allow_LargePage && Alloc_Size >= Windows_LargePageSize);

  if (!Large_Page_Condition)
    goto Label_Mid_Page;

  Label_Large_Page:;
    HANDLE token;
    TOKEN_PRIVILEGES TP;
    LUID luid;

    WINBOOL Open_Process_Token = OpenProcessToken(
      GetCurrentProcess(),
      TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY,
      &token
    );

    if (!Open_Process_Token)
      goto Label_Mid_Page;

    WINBOOL Lookup_Privilege_Value_W = LookupPrivilegeValueW(NULL, L"SeLockMemoryPrivilege", &luid);
    
    if (!Lookup_Privilege_Value_W) {
      CloseHandle(token);
      goto Label_Mid_Page;}

    TP.PrivilegeCount = 1;
    TP.Privileges[0].Luid = luid;

    TP.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

    WINBOOL Adjust_Token_Privileges =
      AdjustTokenPrivileges(token, FALSE, &TP, 0, NULL, NULL);

    if (!Adjust_Token_Privileges) {
      CloseHandle(token);
      goto Label_Mid_Page;
    }

    if (GetLastError() == ERROR_NOT_ALL_ASSIGNED) {
      CloseHandle(token);
      goto Label_Mid_Page;
    }

    Round_Size =
      (Alloc_Size + sizeof(Arena_Struct) + Mask_LargePageSize) & Mask_Inverse_LargePageSize;

    base = VirtualAlloc(
      NULL,
      Round_Size,
      MEM_RESERVE | MEM_COMMIT | MEM_LARGE_PAGES,
      PAGE_READWRITE
    );

    TP.Privileges[0].Attributes = 0;
    AdjustTokenPrivileges(token, FALSE, &TP, 0, NULL, NULL);

    CloseHandle(token);

    if (!base)
      goto Label_Mid_Page;

    Large_Page = True;
    Round_ESize = 0;

    goto End;

  Label_Mid_Page:;
    Bool Mid_Page_Condition = (Allow_MidPage && Alloc_Size >= Windows_MidPageSize);

    if (!Mid_Page_Condition)
      goto Label_Normal_Page;

    Round_Size =
      (Alloc_Size + sizeof(Arena_Struct) + Mask_MidPageSize) & Mask_Inverse_MidPageSize;

    base = VirtualAlloc2(
      NULL,
      NULL,
      Round_Size,
      MEM_RESERVE | MEM_64K_PAGES,
      PAGE_READWRITE,
      NULL,
      0
    );

    if (!base)
      goto Label_Normal_Page;

    if ((u64)base & Mask_MidPageSize) {
      if (EAlloc_Size != 1)
        Round_ESize = 
          (EAlloc_Size + Mask_PageSize) & Mask_Inverse_PageSize;
      
      Commit_Size = Windows_PageSize;

      goto Commit_Area;
    }

    if (EAlloc_Size != 1)
      Round_ESize = 
        (EAlloc_Size + Mask_MidPageSize) & Mask_Inverse_MidPageSize;

    Mid_Page = True;
    Commit_Size = Windows_MidPageSize;

    goto Commit_Area;

  Label_Normal_Page:;
    Round_Size =
      (Alloc_Size + sizeof(Arena_Struct) + Mask_PageSize) & Mask_Inverse_PageSize;
    
    base = VirtualAlloc(
      NULL,
      Round_Size,
      MEM_RESERVE,
      PAGE_READWRITE
    );

    if (!base)
      return NULL;

    if (EAlloc_Size != 1)
      Round_ESize = 
        (EAlloc_Size + Mask_PageSize) & Mask_Inverse_PageSize;

    Commit_Size = Windows_PageSize;
    goto Commit_Area;

  Commit_Area:;
    if ((EAlloc_Size != 1) && Round_Size >= Round_ESize * 2)
      Commit_Size = Round_ESize;

    generic_pt commit_base = VirtualAlloc(
      base,
      Commit_Size,
      MEM_COMMIT,
      PAGE_READWRITE
    );

    if (!commit_base) {
      VirtualFree(
        base,
        0,
        MEM_RELEASE
      );

      return NULL;
    }
    printf("0 AAAAAAAAAAA\n\n ");

    goto End;

  End:;
    Arena_Struct *Alloc = (Arena_Struct *)base;

    Alloc->Init = Alloc->Offset = (byte_pt)Alloc + sizeof(*Alloc);
    Alloc->End = (byte_pt)Alloc + Round_Size;

    if (Large_Page)
      Alloc->Commited = Alloc->End;
    else
      Alloc->Commited = (byte_pt)Alloc + Commit_Size;

    if (EAlloc_Size != 1)
      Alloc->EAlloc_Size = Round_ESize;
    else
      Alloc->EAlloc_Size = Round_Size;

    Alloc->Large_Page = Large_Page;
    Alloc->Mid_Page   = Mid_Page;

    return Alloc;
}

generic_pt Arena_Alloc(Arena_Struct *Alloc, u64 Alloc_Size) {
  byte_pt Offset = Alloc->Offset;
  
  u64 Available = (u64) (Alloc->Commited - Offset);

  if (Alloc_Size <= Available) {
    Alloc->Offset += Alloc_Size;
    return Offset;
  }

  if (Alloc->Large_Page)
    return NULL;

  u64 Remaining = Alloc->End - Alloc->Commited;

  u64 Unaligned_Commit_Size = Alloc_Size - Available;
  
  if (Unaligned_Commit_Size > Remaining){
    return NULL;}

  u64 Aligned_Commit_Size;

  if (Alloc->Mid_Page)
    Aligned_Commit_Size = (Unaligned_Commit_Size + Mask_MidPageSize) & Mask_Inverse_MidPageSize;
  else
    Aligned_Commit_Size = (Unaligned_Commit_Size + Mask_PageSize) & Mask_Inverse_PageSize;

  u64 Commit_Size;

  if (Aligned_Commit_Size > Remaining)
    Commit_Size = Remaining;
  else
    Commit_Size = Aligned_Commit_Size;

  generic_pt base = VirtualAlloc(
    (generic_pt)Alloc->Commited,
    Commit_Size,
    MEM_COMMIT,
    PAGE_READWRITE
  );

  if (!base){
    return NULL;}

  Alloc->Commited += Commit_Size;
  Alloc->Offset += Alloc_Size;

  return (generic_pt)Offset;
}

non_return Arena_Offset(Arena_Struct *Alloc, u64 Offset) {
  if (Offset < (u64) (Alloc->End-Alloc->Init))
    Alloc->Offset = Alloc->Init + Offset;
}

non_return Arena_Reset(Arena_Struct *Alloc) {
  Alloc->Offset = Alloc->Init;
}

non_return Arena_Decommit_All(Arena_Struct *Alloc) {
  Arena_Reset(Alloc);
  if (Alloc->Large_Page)
    return;

  VirtualFree(
    Alloc+Windows_PageSize,
    (u64)Alloc->Commited-Windows_PageSize,
    MEM_DECOMMIT
  );
}

non_return Arena_End(Arena_Struct **Alloc) {
  VirtualFree(
    *Alloc,
    0,
    MEM_RELEASE
  );

  *Alloc = NULL;
}