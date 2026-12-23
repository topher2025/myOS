# Size of the image, in MiB.
HDD_SIZE=64

# Geometry to format the partition with. Older mtools require one; 64 heads of
# 32 sectors make a cylinder exactly 1 MiB in size.
HDD_HEADS=64
HDD_SECTORS_PER_TRACK=32
HDD_CYLINDER_SECTORS=$(( HDD_HEADS * HDD_SECTORS_PER_TRACK ))

# Partition layout. sgdisk lays the partition out as GPT before converting the
# table to MBR, so the first and last cylinders are left to the GPT structures.
HDD_PART_START=$HDD_CYLINDER_SECTORS
HDD_PART_SECTORS=$(( (HDD_SIZE - 2) * HDD_CYLINDER_SECTORS ))
HDD_PART_END=$(( HDD_PART_START + HDD_PART_SECTORS - 1 ))
HDD_PART_OFFSET=$(( HDD_PART_START * 512 ))

# Create an empty zeroed-out image file.
dd if=/dev/zero bs=1024k count=0 seek=$HDD_SIZE of=image.hdd

# Create a partition table with a single partition.
PATH=$PATH:/usr/sbin:/sbin sgdisk image.hdd -n 1:$HDD_PART_START:$HDD_PART_END -t 1:ef00 -m 1

# Download and extract the latest Limine binary release.
curl -fL -o limine-binary.tar.gz https://github.com/Limine-Bootloader/Limine/releases/latest/download/limine-binary.tar.gz
gunzip < limine-binary.tar.gz | tar -xf -

# Build "limine" utility.
make -C limine-binary

# Install the Limine BIOS stages onto the image.
./limine-binary/limine bios-install image.hdd

# Format the partition as FAT. mtools are given the partition as a byte offset
# into the image, along with its size and geometry, which older releases cannot
# work out by themselves.
mformat -i image.hdd@@$HDD_PART_OFFSET -T $HDD_PART_SECTORS -h $HDD_HEADS -s $HDD_SECTORS_PER_TRACK ::

# Make relevant subdirectories.
mmd -i image.hdd@@$HDD_PART_OFFSET ::/EFI ::/EFI/BOOT ::/boot ::/boot/limine

# Copy over the relevant files.
mcopy -i image.hdd@@$HDD_PART_OFFSET bin/myos ::/boot
mcopy -i image.hdd@@$HDD_PART_OFFSET limine.conf limine-binary/limine-bios.sys ::/boot/limine
mcopy -i image.hdd@@$HDD_PART_OFFSET limine-binary/BOOTX64.EFI ::/EFI/BOOT
mcopy -i image.hdd@@$HDD_PART_OFFSET limine-binary/BOOTIA32.EFI ::/EFI/BOOT
