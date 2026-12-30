% Gramática do programa

define program
    [repeat statement]
end define

define statement
    [let_stmt]
  | [print_stmt]
  | [ir_stmt]
end define

define let_stmt
    'let [id] '= [number] '+ [number] '; [NL]
end define

define print_stmt
    'print [id] '; [NL]
end define

% Gramática da IR

define ir_stmt
    'PUSH [number] '; [NL]
  | 'ADD '; [NL]
  | 'STORE [id] '; [NL]
  | 'LOAD [id] '; [NL]
  | 'PRINT '; [NL]
end define

% Entrada do compilador

function main
    replace [program]
        P [program]
    by
        P [compileLet] [compilePrint]
end function

% Compila declarações

rule compileLet
    replace [repeat statement]
        'let X [id] '= A [number] '+ B [number] ';
        Rest [repeat statement]

    construct Code [repeat statement]
        PUSH A ';
        PUSH B ';
        ADD ';
        STORE X ';

    by
        Code [. Rest]
end rule

% Compila impressão

rule compilePrint
    replace [repeat statement]
        'print X [id] ';
        Rest [repeat statement]

    construct Code [repeat statement]
        LOAD X ';
        PRINT ';

    by
        Code [. Rest]
end rule