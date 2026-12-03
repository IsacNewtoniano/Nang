section .text
global main
extern ExitProcess

main:
    mov ecx, 1
    call ExitProcess

section .data
written: dq 0