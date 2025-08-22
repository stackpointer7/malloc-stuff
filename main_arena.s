.global _start
.extern printf, malloc, free
.section .text
_start:
mov $2048, %edi
call malloc
mov %rax, %r14
mov $2048, %edi
call malloc
mov %rax, %r15
mov %r14, %rdi
call free
mov (%r14), %r14
lea -96(%r14), %rsi
lea fmt_str, %rdi
call printf
mov %r15, %rdi
call free
mov $60, %eax
syscall
.section .data
fmt_str: .string "main_arena: %p\n"
