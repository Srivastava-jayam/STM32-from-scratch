/* Jayam Srivastava */

ENTRY(reset)

MEMORY
{
	FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
	RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
	.text :
	{
		KEEP(*(.vectors))
		*(.text .text.*)
		*(.rodata .rodata.*)
		. = ALIGN(4);
	} > FLASH

	.data :
	{
		_sdata = .;
		*(.data .data.*)
		. = ALIGN(4);
		_edata = .;
	} > RAM AT > FLASH

	_sidata = LOADADDR(.data);

	.bss (NOLOAD) :
	{
		_sbss = .;
		*(.bss .bss.* COMMON)
		. = ALIGN(4);
		_ebss = .;
	} > RAM

	ASSERT(_ebss + 4K <= _estack, "no room left for the stack")

	/DISCARD/ :
	{
		*(.ARM.exidx* .ARM.extab*)
	}
}
