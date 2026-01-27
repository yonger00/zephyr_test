/*
 * Copyright (c) 2024, SKG
 * Adapted from Zephyr fatfs_fstab sample
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <ff.h>
#include <zephyr/device.h>
#include <zephyr/fs/fs.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/storage/disk_access.h>
#include <zephyr/dfu/mcuboot.h> // New include for MCUBoot DFU APIs
#include <zephyr/sys/reboot.h>  // New include for system reboot API

LOG_MODULE_REGISTER(main, LOG_LEVEL_DBG);

#define AUTOMOUNT_NODE DT_NODELABEL(fatfs_sd)
FS_FSTAB_DECLARE_ENTRY(AUTOMOUNT_NODE);

/* file path will be constructed from the automount mount point at runtime */

int main(void)
{
    struct fs_file_t file;
    int rc;
    static const char data[] = "Hello from fstab!";
    struct fs_mount_t *auto_mount_point = &FS_FSTAB_ENTRY(AUTOMOUNT_NODE);
    struct fs_dirent stat;

    LOG_INF("Starting fstab FATFS test on eMMC");
    LOG_INF("Mount point: %s", auto_mount_point->mnt_point);

    char file_path[64];
    (void)snprintf(file_path, sizeof(file_path), "%s/test.txt", auto_mount_point->mnt_point);

    /* The file system should be automatically mounted */
    /* Check if the file is there from a previous run */
    rc = fs_stat(file_path, &stat);
    if (rc == 0) {
        LOG_INF("File %s exists, size=%d. Deleting it.", file_path, stat.size);
        fs_unlink(file_path);
    } else {
        LOG_INF("File %s does not exist. This is expected on first run.", file_path);
    }


    fs_file_t_init(&file);

    LOG_INF("Creating new file: %s", file_path);
    rc = fs_open(&file, file_path, FS_O_CREATE | FS_O_WRITE);
    if (rc != 0) {
        LOG_ERR("Failed to open file for writing, error: %d", rc);
        return rc;
    }

    LOG_INF("Writing data: '%s'", data);
    rc = fs_write(&file, data, strlen(data));
    if (rc < 0) {
        LOG_ERR("Writing to file failed, error: %d", rc);
        return rc;
    }
    LOG_INF("Wrote %d bytes", rc);

    rc = fs_close(&file);
    if (rc != 0) {
        LOG_ERR("Closing file failed, error: %d", rc);
        return rc;
    }

    /* Is the file there now? */
    rc = fs_stat(file_path, &stat);
    if (rc != 0) {
        LOG_ERR("File status check failed after write, error: %d", rc);
        return rc;
    }

    LOG_INF("File %s created successfully, size=%d", file_path, stat.size);
    LOG_INF("FATFS fstab test successful!@");

#if 0
    LOG_INF("This is ota test , version 2!");
    while (1) {
        k_sleep(K_SECONDS(1));
        LOG_INF("This is ota test , version 2!...");
    }
#else
     
    k_sleep(K_SECONDS(1));
    int err;
    LOG_INF("Application V1.0.0 is running. Requesting upgrade...");
    err = boot_request_upgrade(BOOT_UPGRADE_PERMANENT);
    if (err) {
        LOG_ERR("Failed to request upgrade: %d", err);
    } else {
        LOG_INF("Upgrade requested, rebooting to perform swap.");
        sys_reboot(SYS_REBOOT_COLD);
    }
    
#endif
    return 0;
}
