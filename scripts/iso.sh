#!/bin/sh
set -eu

SCRIPT_DIR=$(CDPATH= cd "$(dirname "$0")" && pwd)
cd "$SCRIPT_DIR/.."

if [ "$#" -gt 1 ]; then
    echo "Usage: sh scripts/iso.sh [version]" >&2
    exit 2
fi

VERSION=${1:-dev}
case "$VERSION" in
    ''|*[!A-Za-z0-9._-]*)
        echo "Version may contain only letters, numbers, '.', '_', and '-'" >&2
        exit 2
        ;;
esac

LIMINE_DIR=build/limine-binary
ISO_ROOT=build/iso_root
ISO_IMAGE="iso/image-$VERSION.iso"

mkdir -p build iso

# Download and extract the latest Limine binary release.
curl -fL -o build/limine-binary.tar.gz https://github.com/Limine-Bootloader/Limine/releases/latest/download/limine-binary.tar.gz
gunzip < build/limine-binary.tar.gz | tar -xf - -C build

# Build "limine" utility.
make -C "$LIMINE_DIR"

# Create a directory which will be our ISO root.
mkdir -p "$ISO_ROOT"

# Copy the relevant files over.
mkdir -p "$ISO_ROOT/boot"
cp -v bin/myos "$ISO_ROOT/boot/"
mkdir -p "$ISO_ROOT/boot/limine"
cp -v limine.conf "$LIMINE_DIR/limine-bios.sys" "$LIMINE_DIR/limine-bios-cd.bin" \
      "$LIMINE_DIR/limine-uefi-cd.bin" "$ISO_ROOT/boot/limine/"

# Create the EFI boot tree and copy Limine's EFI executables over.
mkdir -p "$ISO_ROOT/EFI/BOOT"
cp -v "$LIMINE_DIR/BOOTX64.EFI" "$ISO_ROOT/EFI/BOOT/"
cp -v "$LIMINE_DIR/BOOTIA32.EFI" "$ISO_ROOT/EFI/BOOT/"

# Create the bootable ISO.
xorriso -as mkisofs -R -r -J -b boot/limine/limine-bios-cd.bin \
        -no-emul-boot -boot-load-size 4 -boot-info-table -hfsplus \
        -apm-block-size 2048 --efi-boot boot/limine/limine-uefi-cd.bin \
        -efi-boot-part --efi-boot-image --protective-msdos-label \
        "$ISO_ROOT" -o "$ISO_IMAGE"

# Install Limine stage 1 and 2 for legacy BIOS boot.
"$LIMINE_DIR/limine" bios-install "$ISO_IMAGE"
