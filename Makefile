all:
	set -euo pipefail

	mkdir -p build

	arm-none-eabi-gcc \
	    -mcpu=cortex-m3 \
	    -mthumb \
	    -mfloat-abi=soft \
	    -ffreestanding \
	    -fno-builtin \
	    -fno-exceptions \
	    -fdata-sections \
	    -ffunction-sections \
	    -fno-unwind-tables \
	    -fno-asynchronous-unwind-tables \
	    -Os \
	    -g \
	    -ffreestanding \
	    -fno-builtin \
	    -fdata-sections \
	    -ffunction-sections \
	    -Wall -Wextra \
	    -nostdlib \
	    -Wl,--gc-sections \
	    -Wl,--build-id=none \
	    -T linker.ld \
	    -Wl,-Map=build/kernel.map \
	    startup.c src/*.c\
	    -o build/kernel.elf

	arm-none-eabi-objcopy \
	    -O binary \
	    build/kernel.elf \
	    build/kernel.bin

	arm-none-eabi-objcopy \
	    -O ihex \
	    build/kernel.elf \
	    build/kernel.hex

	arm-none-eabi-objcopy \
		-I binary \
		-O ihex \
		--change-addresses 0x08007000 \
		build/initfs.bin \
		build/initfs.hex

	srec_cat \
		build/kernel.hex -Intel \
		build/initfs.hex -Intel \
		-o build/firmware.hex -Intel

flash:
	st-flash --format ihex write build/firmware.hex
#	sudo picocom -b 115200 /dev/ttyACM0
