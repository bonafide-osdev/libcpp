/* startcpp.o is first on the link line, so its header starts .text */
SECTIONS
{
	.text 0x400000 :
	{
		*(.text)
		*(.text.*)
	}
	.rodata :
	{
		*(.rodata)
		*(.rodata.*)
		*(.gnu.linkonce.r.*)
	}
	.data :	
	{
		/* Each list starts with its length and ends with 0. Modern gcc puts
		   constructors in .init_array (and destructors in .fini_array),
		   older ones in .ctors and .dtors */
		_CTOR_LIST__ = .; LONG((_CTOR_END__ - _CTOR_LIST__) / 4 - 2) *(.init_array*) *(.ctors*) LONG(0) _CTOR_END__ = .;
		_DTOR_LIST__ = .; LONG((_DTOR_END__ - _DTOR_LIST__) / 4 - 2) *(.fini_array*) *(.dtors*) LONG(0) _DTOR_END__ = .;
		*(.data)
		*(.data.*)
	}
	end_of_data = . ;
	.bss :
	{
		*(.bss)
		*(.bss.*)
		*(COMMON)
	}
	end_of_bss = . ;
	/DISCARD/ : { *(.eh_frame) *(.comment) *(.note*) }
}
