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












#include "Librarys/Files.c"
#include "Librarys/Mem.c"
#include "Librarys/Terminal.c"

#include "Headers/Types.h"
#include "Headers/Utils.h"

#include "Headers/Main.h"
#include "Headers/Structs.h"

#include <stdio.h>
#include <wchar.h>
#include <windows.h>

#define Nang_Directory_Buffer_Size 256

int main(int ArgC, char **ArgV) {
  system("cls");
  SetConsoleOutputCP(CP_UTF8);
  SetConsoleCP(CP_UTF8);

  Arena_Struct *Alloc = Arena_Init(KiB(32), KiB(8), False, False);
  
  wchar_t *Nang_Directory = (wchar_t *)Arena_Alloc(Alloc, Nang_Directory_Buffer_Size * sizeof(wchar_t));

  DWORD Size = GetCurrentDirectoryW(
    Nang_Directory_Buffer_Size,
    Nang_Directory
  );

  if (Size == 0) {
    printf("Error getting current directory: %lu\n", GetLastError());
    return 1;
  }
  
  for (u8 i = 0; i <= Size; i++){
    putwchar(Nang_Directory[i]);
  }

  progress(50, 20);

  if (ArgC < 2){
    printf("");
  }
  printf("\n\n");
  for (int I = 0; I < ArgC; I++) {
    printf("ArgV[%u] = %s\n", I, ArgV[I]);
  }

    FileView View;

  if (!File_OpenRead(L"code.nang", &View)) {
    printf("Não foi possível abrir o arquivo.\n");
    return 1;
  }

  printf("KARALHO\n");
  const unsigned char *Bytes =
    (const unsigned char *)View.Data;

  for (uint64_t i = 0; i < View.Size; i++) {
    putchar(Bytes[i]);
  }

  fwrite(View.Data, 1, (size_t)View.Size, stdout);

  File_Close(&View);

  return 0;
}

// Current Compile C args:\
clang -O3 -o Nang.exe Source/Nang.c -lwinmm -ladvapi32 -lonecore
// Current Compile Nang args:\
./nang .build