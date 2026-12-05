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
  static void *Pre_Lexer_Table[256] = {
    //* Invisibles
    &&Pre_Lexer_NULL                , &&Pre_Lexer_StartOfHeading       , &&Pre_Lexer_StartOfText        ,
    &&Pre_Lexer_EndOfText           , &&Pre_Lexer_Enquiry              , &&Pre_Lexer_End_Of_Transmission  , &&Pre_Lexer_Bell_Alert, &&Pre_Lexer_Bell_Alert,
    &&Pre_Lexer_Backspace           , &&Pre_Lexer_Horizontal_Tab       , &&Pre_Lexer_Line_Feerd         , &&Pre_Lexer_Vertical_Tabulation,
    &&Pre_Lexer_Form_Feed           , &&Pre_Lexer_Carriage_Return      , &&Pre_Lexer_Shift_Out          , &&Pre_Lexer_Shift_In,
    &&Pre_Lexer_Data_Link_Escape    , &&Pre_Lexer_Device_Control_One   , &&Pre_Lexer_Device_Control_Two , &&Pre_Lexer_Device_Control_Three,
    &&Pre_Lexer_Device_Control_Four , &&Pre_Lexer_Negative_Acknowledge , &&Pre_Lexer_Synchronous_Idle   , &&Pre_Lexer_End_Of_Transmission_Block,
    &&Pre_Lexer_Cancel              , &&Pre_Lexer_End_Of_Medium        , &&Pre_Lexer_Substitute         , &&Pre_Lexer_Escape,
    &&Pre_Lexer_File_Separator      , &&Pre_Lexer_Group_Separator      , &&Pre_Lexer_Record_Separator   , &&Pre_Lexer_Unit_Separator,
    
    //* Visibles
    &&Pre_Lexer_Space,

    &&Pre_Lexer_Exclamation_Mark,
    &&Pre_Lexer_Double_Quotes,
    &&Pre_Lexer_Number_Sign,
    &&Pre_Lexer_Dollar,
    &&Pre_Lexer_Per_Cent_Sign,
    &&Pre_Lexer_Ampersand,
    &&Pre_Lexer_Single_Quote,
    &&Pre_Lexer_Open_Parenthesis,
    &&Pre_Lexer_Close_Parenthesis,
    &&Pre_Lexer_Asterisk,
    &&Pre_Lexer_Plus,
    &&Pre_Lexer_Comma,
    &&Pre_Lexer_Hyphen_Minus,
    &&Pre_Lexer_Dot,
    &&Pre_Lexer_Slash,
    &&Pre_Lexer_0,
    &&Pre_Lexer_1,
    &&Pre_Lexer_2,
    &&Pre_Lexer_3,
    &&Pre_Lexer_4,
    &&Pre_Lexer_5,
    &&Pre_Lexer_6,
    &&Pre_Lexer_7,
    &&Pre_Lexer_8,
    &&Pre_Lexer_9,
    &&Pre_Lexer_Colon,
    &&Pre_Lexer_Semi_Colon,
    &&Pre_Lexer_Less_Than,
    &&Pre_Lexer_Equals,
    &&Pre_Lexer_Greater_Than,
    &&Pre_Lexer_Question_Mark,
    &&Pre_Lexer_At_Sign,

    &&Pre_Lexer_A,&&Pre_Lexer_B,
    &&Pre_Lexer_C, &&Pre_Lexer_D, &&Pre_Lexer_E,&&Pre_Lexer_F,
    &&Pre_Lexer_G, &&Pre_Lexer_H, &&Pre_Lexer_I,&&Pre_Lexer_J,
    &&Pre_Lexer_K, &&Pre_Lexer_L, &&Pre_Lexer_M,&&Pre_Lexer_N,
    &&Pre_Lexer_O, &&Pre_Lexer_P, &&Pre_Lexer_Q,&&Pre_Lexer_R,
    &&Pre_Lexer_S, &&Pre_Lexer_T, &&Pre_Lexer_U,&&Pre_Lexer_V,
    &&Pre_Lexer_W, &&Pre_Lexer_X, &&Pre_Lexer_Y,&&Pre_Lexer_Z,

    &&Pre_Lexer_Opening_Bracket,
    &&Pre_Lexer_Backslash,
    &&Pre_Lexer_Closing_Bracket,
    &&Pre_Lexer_Circumflex,
    &&Pre_Lexer_Underscore,
    &&Pre_Lexer_Grave_Ascemt,

    &&Pre_Lexer_a, &&Pre_Lexer_b, &&Pre_Lexer_c,&&Pre_Lexer_d,
    &&Pre_Lexer_e, &&Pre_Lexer_f, &&Pre_Lexer_g,&&Pre_Lexer_h,
    &&Pre_Lexer_i, &&Pre_Lexer_j, &&Pre_Lexer_k,&&Pre_Lexer_l,
    &&Pre_Lexer_m, &&Pre_Lexer_n, &&Pre_Lexer_o,&&Pre_Lexer_p,
    &&Pre_Lexer_q, &&Pre_Lexer_r, &&Pre_Lexer_s,&&Pre_Lexer_t,
    &&Pre_Lexer_u, &&Pre_Lexer_v, &&Pre_Lexer_w,&&Pre_Lexer_x,
    &&Pre_Lexer_y, &&Pre_Lexer_z,

    &&Pre_Lexer_OpeningBrace,
    &&Pre_Lexer_Vertical_Bar,
    &&Pre_Lexer_Closing_Brace,
    &&Pre_Lexer_Equivalency_Sign_Tilde,
    &&Pre_Lexer_Delete,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
    &&Pre_Lexer_Out_Of_Range,
  };

  u8 Current_Type = 0;

Pre_Lexer_NULL:
Pre_Lexer_StartOfHeading:
Pre_Lexer_StartOfText:
Pre_Lexer_EndOfText:
Pre_Lexer_Enquiry:
Pre_Lexer_End_Of_Transmission:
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

Pre_Lexer_Exclamation_Mark:
Pre_Lexer_Double_Quotes:
Pre_Lexer_Number_Sign:
Pre_Lexer_Dollar:
Pre_Lexer_Per_Cent_Sign:
Pre_Lexer_Ampersand:
Pre_Lexer_Single_Quote:
Pre_Lexer_Open_Parenthesis:
Pre_Lexer_Close_Parenthesis:
Pre_Lexer_Asterisk:
Pre_Lexer_Plus:
Pre_Lexer_Comma:
Pre_Lexer_Hyphen_Minus:
Pre_Lexer_Dot:
Pre_Lexer_Slash:
Pre_Lexer_0:
Pre_Lexer_1:
Pre_Lexer_2:
Pre_Lexer_3:
Pre_Lexer_4:
Pre_Lexer_5:
Pre_Lexer_6:
Pre_Lexer_7:
Pre_Lexer_8:
Pre_Lexer_9:
Pre_Lexer_Colon:
Pre_Lexer_Semi_Colon:
Pre_Lexer_Less_Than:
Pre_Lexer_Equals:
Pre_Lexer_Greater_Than:
Pre_Lexer_Question_Mark:
Pre_Lexer_At_Sign:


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

Pre_Lexer_Opening_Bracket:
Pre_Lexer_Backslash:
Pre_Lexer_Closing_Bracket:
Pre_Lexer_Circumflex:
Pre_Lexer_Underscore:
Pre_Lexer_Grave_Ascemt:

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

Pre_Lexer_OpeningBrace:
Pre_Lexer_Vertical_Bar:
Pre_Lexer_Closing_Brace:
Pre_Lexer_Equivalency_Sign_Tilde:
Pre_Lexer_Delete: //127
Pre_Lexer_Out_Of_Range: // 128...255
// ....
};