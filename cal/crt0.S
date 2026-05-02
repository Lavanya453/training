.section .text
.global Reset_Handler

Reset_Handler:
    ldr r0, =_stack_top   // load address into r0
    mov sp, r0            // move to stack pointer

    bl main

loop:
    b loop