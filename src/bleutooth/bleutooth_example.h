#include <zephyr/types.h>
#include <stddef.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/util.h>

#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/hci.h>

#define DEVICE_NAME "Test beacon"
#define DEVICE_NAME_LEN (sizeof(DEVICE_NAME) - 1)

// Based on the Eddystone specifications
static const struct bt_data ad[] = {
    BT_DATA_BYTES(BT_DATA_FLAGS, BT_LE_AD_NO_BREDR),
    BT_DATA_BYTES(BT_DATA_UUID16_ALL, 0xaa, 0xfe),
    BT_DATA_BYTES(BT_DATA_SVC_DATA16, 
                  0xaa, 0xfe,   // Eddystone UUID
                  0x10,         // Eddystone URL frame type
                  0x00,         // Tx power at 0m
                  0x00,         // URL scheme www.
                  'z', 'e', 'p', 'h', 'y', 'r',
		          'p', 'r', 'o', 'j', 'e', 'c', 't',
                  0x08)         // .org
};

// Scan response data
static const struct bt_data sd[] = {
    BT_DATA(BT_DATA_NAME_COMPLETE, DEVICE_NAME, DEVICE_NAME_LEN),
};

static void bt_ready(int err);

void bt_main();
