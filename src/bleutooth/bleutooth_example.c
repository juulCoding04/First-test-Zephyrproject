#include "bleutooth_example.h"
#include "zephyr/bluetooth/addr.h"
#include "zephyr/bluetooth/bluetooth.h"
#include "zephyr/sys/printk.h"
#include "zephyr/sys/util.h"
#include <stddef.h>

static void bt_ready(int err) {
    char addr_s[BT_ADDR_LE_STR_LEN];
    bt_addr_le_t addr = {0};
    size_t count = 1;

    if (err) {
        printk("Bleutooth init failed (err %d)\n", err);
        return;
    }

    printk("Bleutooth initialized!\n");

    // Start advertising
    err = bt_le_adv_start(BT_LE_ADV_NCONN_IDENTITY, ad, ARRAY_SIZE(ad), sd, ARRAY_SIZE(sd));

    if (err) {
        printk("Advertising failed to start (err: %d)\n", err);
        return;
    }

    bt_id_get(&addr, &count);
    bt_addr_le_to_str(&addr, addr_s, sizeof(addr_s));

    printk("Beacon started advertising as %s\n", addr_s);
}

void bt_main() {
    int err;

    printk("Starting Beacon\n");

    err = bt_enable(bt_ready);
    if (err) {
        printk("Bleutooth init failed (err %d)\n", err);
    }
    return;
}
