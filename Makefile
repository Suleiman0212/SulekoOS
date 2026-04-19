.PHONY: all clean kernel boot image run usb

BUILD = build
KERNEL_BUILD = kernel/build
BOOT_BUILD = boot/build
OVMF_CODE = ovmf/OVMF_CODE.4m.fd
OVMF_VARS = ovmf/OVMF_VARS.4m.fd

all: kernel boot image run

clean:
	rm -rf $(KERNEL_BUILD) $(BOOT_BUILD)
	cp ovmf/OVMF_VARS.4m.fd.orig $(OVMF_VARS)

kernel:
	cmake -S kernel -B $(KERNEL_BUILD) -DCMAKE_BUILD_TYPE=Release 2>/dev/null || true
	cmake --build $(KERNEL_BUILD)

boot:
	cmake -S boot -B $(BOOT_BUILD) -DCMAKE_BUILD_TYPE=Release 2>/dev/null || true
	cmake --build $(BOOT_BUILD)

image:
	@echo "==> Creating FAT image..."
	dd if=/dev/zero of=$(BUILD)/fat.img bs=1M count=40 status=none
	mformat -i $(BUILD)/fat.img -F ::
	mmd -i $(BUILD)/fat.img ::/EFI
	mmd -i $(BUILD)/fat.img ::/EFI/BOOT
	mcopy -i $(BUILD)/fat.img $(BOOT_BUILD)/BOOTX64.EFI ::/EFI/BOOT/BOOTX64.EFI
	mcopy -i $(BUILD)/fat.img $(KERNEL_BUILD)/kernel.elf ::/
	@echo "==> Creating ISO..."
	mkdir -p $(BUILD)/iso
	cp $(BUILD)/fat.img $(BUILD)/iso/fat.img
	xorriso -as mkisofs -R -f \
		-e fat.img -no-emul-boot \
		-o $(BUILD)/suleko.iso \
		$(BUILD)/iso 2>/dev/null
	@echo "==> Done: $(BUILD)/suleko.iso"

run:
	qemu-system-x86_64 \
		-drive if=pflash,format=raw,readonly=on,file=$(OVMF_CODE) \
		-drive if=pflash,format=raw,file=$(OVMF_VARS) \
		-cdrom $(BUILD)/suleko.iso \
		-display sdl

usb:
	@echo "Available devices:"
	@lsblk -d -o NAME,SIZE,MODEL | grep -v loop
	@echo ""
	@read -p "Enter target device (e.g. /dev/sdb): " dev; \
	if [ -z "$$dev" ]; then echo "Aborted."; exit 1; fi; \
	if [ ! -b "$$dev" ]; then echo "Device not found: $$dev"; exit 1; fi; \
	echo "WARNING: $$dev will be overwritten!"; \
	read -p "Continue? (yes/no): " confirm; \
	if [ "$$confirm" != "yes" ]; then echo "Aborted."; exit 1; fi; \
	sudo dd if=$(BUILD)/fat.img of=$$dev bs=4M status=progress && sync; \
	echo "Done: $$dev"
