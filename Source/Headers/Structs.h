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

#include "Types.h"


typedef __attribute__((aligned(8))) struct {
  u8 *data;
  u16 Lenght;
} generic_string;

typedef enum: u8 {
  If_Key,
  Else_Key,
  Match_Key,
  Case_Key,
  Coringa_Key,
  Function_Key,
  Class_Key,
  Struct_Key,
  Record_Key,
  Break_Key,
  Continue_Key,
  Return_Key,
  Defer_Key,
  Inline_Key,
  FuncSpec_Key,
  Variable_Key,
  Expressio_Key,
} Special_Names;

typedef enum: u8 {
  Imut_Type,
  mut_Type,
  ReadOnly_Type,
  Private_Type,
  Public_Type,
} VisibilityType;

typedef enum: u8 {
  U8_Type,
  U16_Type,
  U32_Type,
  U64_Type,
  U80_Type,
  U128_Type,
  U256_Type,

  I8_Type,
  I16_Type,
  I32_Type,
  I64_Type,
  I128_Type,
  I80_Type,
  I256_Type,

  F16_Type,
  F32_Type,
  F64_Type,
  F80_Type,
  F128_Type,
  F256_Type,

  ClassPointer_Type,
  StructPointer_Type,
  RecordPointer_Type,
  GenericPointer_Type,
  FunctionPointer_Type,

} Type;

typedef enum: u8 {
  Add_Type, //* +
  Sub_Type, //* -
  Mul_Type, //* *
  Div_Type, //* /
  Mod_Type, //* %

  Binary_And_Type, //* &
  Binary_Or_Type,  //* |
  Binary_Xor_Type, //* ^
  Binary_Not_Type, //* ~

  And_Type, //* && and
  Or_Type,  //* || or
  Xor_Type, //* ^^ not
  Not_Type, //* ! not

  LeftShift_Type,             //* <<
  RightShift_Type,            //* >>
  Arithmetic_RightShift_Type, //* |>
  Arithmetic_LeftShift_Type,  //* <|
  LeftRotate_Type,            //* <<<
  RightRotate_Type,           //* >>>
  
  Equal_Type,        //* =
  NotEqual_Type,     //* !=
  Greater_Type,      //* >
  GreaterEqual_Type, //* >=
  Less_Type,         //* <
  LessEqual_Type,    //* <=
  
  EqualType_Type,     //* ==
  NotEqualType_Type,  //* !==

  Parenthesis_Type, //* ()
  Bracket_Type,     //* []
  Block_Type,       //* {}
  Dot_Type,         //* .

  Function_Type, //* function call
  Variable_Type, //* variable value
} Expression_Type;

typedef __attribute__((aligned(8))) struct {
  Type Type;

} LPS_Main_Struct;