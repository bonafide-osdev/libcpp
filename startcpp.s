extern _main
extern main
extern _atexit
extern exit_thread_sys
extern __stdio_startup
extern __stdio_shutdown
extern __fenv_startup
extern end_of_data
extern end_of_bss

segment .text

dd 'BFOS'
dd 'APPL'
dd 0 - 'BFOS' - 'APPL'
dd end_of_data
dd end_of_bss
dd start_point

start_point:
	; Reset the BSS
	mov edi, end_of_data
	mov ecx, end_of_bss
	sub ecx, edi

	mov eax, 0
	shr ecx, 2
	cld
	rep stosd

	mov esp, tos
	and esp, 0xfffffff0
	
	call __stdio_startup	; startup the libc, as lib's start.s does
	call __fenv_startup

	call _main
	call main
	call _atexit

	call __stdio_shutdown
        call exit_thread_sys

; 4KB stack, at the moment
segment .bss
resd 1023
tos resd 1
