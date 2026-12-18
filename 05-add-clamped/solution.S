.intel_syntax noprefix
.text
.globl add_clamped
.type add_clamped, @function
add_clamped:
    # TODO: implement the function.
    xor ecx, ecx
    xor r8d, r8d
loop:
    cmp rcx, rdx
    je end
    mov ax, [rdi + rcx * 2]
    shl eax, 16
    sar eax, 16
    mov r9w, [rsi + rcx * 2]
    shl r9d, 16
    sar r9d, 16
    add eax, r9d
    cmp eax, 32767
    jle func1
    mov eax, 32767
    inc r8
    jmp func2
func1:
    cmp eax, -32768
    jge func2
    mov eax, -32768
    inc r8
func2:
    mov [rdi + rcx * 2], ax
    inc rcx
    jmp loop
end:
    mov rax, r8
    ret
.size add_clamped, .-add_clamped
.section .note.GNU-stack,"",@progbits
