#qemu-system-riscv64 -machine virt -kernel build/kernel -device ramfb -bios none -serial stdio  -vnc :31
#qemu-system-riscv64 -M nuclei_evalsoc,download=ddr -cpu nuclei-nx900fd,ext= -kernel build/kernel -device ramfb -bios none -serial stdio  -vnc :31
#qemu-system-riscv64 -M nuclei_evalsoc,download=ddr -cpu nuclei-nx900fd,ext= -kernel build/kernel -bios none -serial stdio  -vnc :31
qemu-system-riscv64 -machine virt -kernel build/qemu_arm2D -device ramfb -bios none -serial stdio  -vnc :31
