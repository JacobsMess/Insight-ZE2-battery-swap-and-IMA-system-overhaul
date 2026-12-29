/* Only the first 64 KB are used: with 128 KB parts in dual-bank mode the second half isn't contiguous (RM0440). */
ENTRY(Reset_Handler)
MEMORY
{
    FLASH (rx)   : ORIGIN = 0x08000000, LENGTH = 60K
    PARAMS (r)   : ORIGIN = 0x0800F000, LENGTH = 4K    /* params.py; erased = safe defaults */
    RAM (rwx)    : ORIGIN = 0x20000000, LENGTH = 80K
}
_estack = ORIGIN(RAM) + LENGTH(RAM);
SECTIONS
{
    .isr_vector : { KEEP(*(.isr_vector)) } > FLASH
    .text : { *(.text*) *(.rodata*) KEEP(*(.init)) KEEP(*(.fini)) . = ALIGN(4); } > FLASH
    .ARM.exidx : { *(.ARM.exidx*) } > FLASH
    .init_array : { PROVIDE_HIDDEN(__preinit_array_start = .); PROVIDE_HIDDEN(__preinit_array_end = .);
                    PROVIDE_HIDDEN(__init_array_start = .); KEEP(*(.init_array*)) PROVIDE_HIDDEN(__init_array_end = .); } > FLASH
    _sidata = LOADADDR(.data);
    .data : { _sdata = .; *(.data*) . = ALIGN(4); _edata = .; } > RAM AT > FLASH
    .bss : { _sbss = .; *(.bss*) *(COMMON) . = ALIGN(4); _ebss = .; } > RAM
    end = _ebss;
    ASSERT(_ebss + 8K <= _estack, "less than 8 KB left for the stack")
}
