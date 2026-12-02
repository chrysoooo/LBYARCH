; DADULA, Alliyah Cristine - S30H
; PEREZ, Clarise Sofia - S30H

default rel

section .data
    align 4
    k1000 dd 1000.0
    k3600 dd 3600.0

section .text
global compute_accel
compute_accel:
    movsxd  rcx, ecx             ; int n -> 64-bit
    test    rcx, rcx
    jle     .done

    movss   xmm3, [k1000]
    divss   xmm3, [k3600]        ; xmm3 = 1000/3600 (km/h -> m/s factor)

.loop:
    movss   xmm0, [rdx + 4]      ; Vf
    subss   xmm0, [rdx]          ; Vf - Vi (km/h)
    mulss   xmm0, xmm3           ; => m/s
    divss   xmm0, [rdx + 8]      ; / T (m/s^2)
    cvtss2si eax, xmm0           ; float -> int, rounded to nearest
    mov     [r8], eax
    add     rdx, 12              ; next row of matrix
    add     r8, 4                ; next int
    dec     rcx
    jnz     .loop

.done:
    ret