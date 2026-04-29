.intel_syntax noprefix
.global ctx_switch_asm
.text
ctx_switch_asm:
    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15

    mov QWORD PTR [rdi], rsp
    mov rsp, QWORD PTR [rsi]

    pop r15 
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx

    ret
    