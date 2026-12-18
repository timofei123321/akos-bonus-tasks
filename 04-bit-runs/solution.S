.intel_syntax noprefix
.text
.globl bit_runs
.type bit_runs, @function
bit_runs:
    # TODO: implement the function.
    xor eax, eax
loop:
    test rdi, rdi
    jz end
    shr rdi, 1
    jnc loop
    test rdi, 1
    jnz loop
    inc eax
    jmp loop
end:
    ret
.size bit_runs, .-bit_runs
.section .note.GNU-stack,"",@progbits
