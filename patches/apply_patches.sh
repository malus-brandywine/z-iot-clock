#!/bin/sh

if [ ! "$1" ]; then
echo "Please specify path to Zephyr source tree"
exit
fi

ZEPHYR_DIR=$1

if [ -d "${ZEPHYR_DIR}" ]; then
echo "Zephyr Directory: $ZEPHYR_DIR"
fi

PATCH_DIR="$(realpath .)"
cd ${ZEPHYR_DIR}

CUR_DIR="$(realpath .)"
git am ${PATCH_DIR}/0004-shields-displays-pimoroni-Added-Pimoroni-Pico-Displa.patch
git am ${PATCH_DIR}/0001-shields-display-Add-Pimoroni-Pico-Display-overlay-fo.patch
git am ${PATCH_DIR}/0002-Add-SNTP-sync-status-flag.patch
