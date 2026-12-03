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










#include "Headers/Types.h"
#include "Headers/Utils.h"

#include "Headers/Structs.h"

non_return LPS(char *File_Name) {
  static void *Pre_Lexer_Table[] = {
    //* Invisibles
    &&Pre_Lexer_NULL                , &&Pre_Lexer_StartOfHeading       , &&Pre_Lexer_StartOfText        ,
    &&Pre_Lexer_EndOfText           , &&Pre_Lexer_Enquiry              , &&Pre_Lexer_Acknowledge        , &&Pre_Lexer_Bell_Alert,
    &&Pre_Lexer_Backspace           , &&Pre_Lexer_Horizontal_Tab       , &&Pre_Lexer_Line_Feerd         , &&Pre_Lexer_Vertical_Tabulation,
    &&Pre_Lexer_Form_Feed           , &&Pre_Lexer_Carriage_Return      , &&Pre_Lexer_Shift_Out          , &&Pre_Lexer_Shift_In,
    &&Pre_Lexer_Data_Link_Escape    , &&Pre_Lexer_Device_Control_One   , &&Pre_Lexer_Device_Control_Two , &&Pre_Lexer_Device_Control_Three,
    &&Pre_Lexer_Device_Control_Four , &&Pre_Lexer_Negative_Acknowledge , &&Pre_Lexer_Synchronous_Idle   , &&Pre_Lexer_End_Of_Transmission_Block,
    &&Pre_Lexer_Cancel              , &&Pre_Lexer_End_Of_Medium        , &&Pre_Lexer_Substitute         , &&Pre_Lexer_Escape,
    &&Pre_Lexer_File_Separator      , &&Pre_Lexer_Group_Separator      , &&Pre_Lexer_Record_Separator   , &&Pre_Lexer_Unit_Separator,

    //* Visibles
    &&Pre_Lexer_Space,
    &&Pre_Lexer_a, &&Pre_Lexer_b, &&Pre_Lexer_c,&&Pre_Lexer_d,
    &&Pre_Lexer_e, &&Pre_Lexer_f, &&Pre_Lexer_g,&&Pre_Lexer_h,
    &&Pre_Lexer_i, &&Pre_Lexer_j, &&Pre_Lexer_k,&&Pre_Lexer_l,
    &&Pre_Lexer_m, &&Pre_Lexer_n, &&Pre_Lexer_o,&&Pre_Lexer_p,
    &&Pre_Lexer_q, &&Pre_Lexer_r, &&Pre_Lexer_s,&&Pre_Lexer_t,
    &&Pre_Lexer_u, &&Pre_Lexer_v, &&Pre_Lexer_w,&&Pre_Lexer_x,
    &&Pre_Lexer_y, &&Pre_Lexer_z, &&Pre_Lexer_A,&&Pre_Lexer_B,
    &&Pre_Lexer_C, &&Pre_Lexer_D, &&Pre_Lexer_E,&&Pre_Lexer_F,
    &&Pre_Lexer_G, &&Pre_Lexer_H, &&Pre_Lexer_I,&&Pre_Lexer_J,
    &&Pre_Lexer_K, &&Pre_Lexer_L, &&Pre_Lexer_M,&&Pre_Lexer_N,
    &&Pre_Lexer_O, &&Pre_Lexer_P, &&Pre_Lexer_Q,&&Pre_Lexer_R,
    &&Pre_Lexer_S, &&Pre_Lexer_T, &&Pre_Lexer_U,&&Pre_Lexer_V,
    &&Pre_Lexer_W, &&Pre_Lexer_X, &&Pre_Lexer_Y,&&Pre_Lexer_Z,
  };

  u8 Current_Type = 0;

Pre_Lexer_NULL:
Pre_Lexer_StartOfHeading:
Pre_Lexer_StartOfText:
Pre_Lexer_EndOfText:
Pre_Lexer_Enquiry:
Pre_Lexer_Acknowledge:
Pre_Lexer_Bell_Alert:
Pre_Lexer_Backspace:
Pre_Lexer_Horizontal_Tab:
Pre_Lexer_Line_Feerd:
Pre_Lexer_Vertical_Tabulation:
Pre_Lexer_Form_Feed:
Pre_Lexer_Carriage_Return:
Pre_Lexer_Shift_Out:
Pre_Lexer_Shift_In:
Pre_Lexer_Data_Link_Escape:
Pre_Lexer_Device_Control_One:
Pre_Lexer_Device_Control_Two:
Pre_Lexer_Device_Control_Three:
Pre_Lexer_Device_Control_Four:
Pre_Lexer_Negative_Acknowledge:
Pre_Lexer_Synchronous_Idle:
Pre_Lexer_End_Of_Transmission_Block:
Pre_Lexer_Cancel:
Pre_Lexer_End_Of_Medium:
Pre_Lexer_Substitute:
Pre_Lexer_Escape:
Pre_Lexer_File_Separator:
Pre_Lexer_Group_Separator:
Pre_Lexer_Record_Separator:
Pre_Lexer_Unit_Separator:

Pre_Lexer_Space:
Pre_Lexer_a:
Pre_Lexer_b:
Pre_Lexer_c:
Pre_Lexer_d:
Pre_Lexer_e:
Pre_Lexer_f:
Pre_Lexer_g:
Pre_Lexer_h:
Pre_Lexer_i:
Pre_Lexer_j:
Pre_Lexer_k:
Pre_Lexer_l:
Pre_Lexer_m:
Pre_Lexer_n:
Pre_Lexer_o:
Pre_Lexer_p:
Pre_Lexer_q:
Pre_Lexer_r:
Pre_Lexer_s:
Pre_Lexer_t:
Pre_Lexer_u:
Pre_Lexer_v:
Pre_Lexer_w:
Pre_Lexer_x:
Pre_Lexer_y:
Pre_Lexer_z:
Pre_Lexer_A:
Pre_Lexer_B:
Pre_Lexer_C:
Pre_Lexer_D:
Pre_Lexer_E:
Pre_Lexer_F:
Pre_Lexer_G:
Pre_Lexer_H:
Pre_Lexer_I:
Pre_Lexer_J:
Pre_Lexer_K:
Pre_Lexer_L:
Pre_Lexer_M:
Pre_Lexer_N:
Pre_Lexer_O:
Pre_Lexer_P:
Pre_Lexer_Q:
Pre_Lexer_R:
Pre_Lexer_S:
Pre_Lexer_T:
Pre_Lexer_U:
Pre_Lexer_V:
Pre_Lexer_W:
Pre_Lexer_X:
Pre_Lexer_Y:
Pre_Lexer_Z:
// ....
};