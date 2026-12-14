/*
 * Copyright (C) 2026 The LineageOS Project
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/*
 * Minimal vendor stub for Qualcomm libthermalclient.so.
 *
 * Sony tone devices use thermanager instead of Qualcomm thermal-engine,
 * while the prebuilt libqti-perfd.so dynamically links against libthermalclient.so.
 */

#include <stddef.h>
#include <string.h>

struct config_instance;

int thermal_client_config_query(char *algo_type, struct config_instance **configs) {
    (void)algo_type;
    if (configs) {
        *configs = NULL;
    }
    return 0;
}

void thermal_client_config_cleanup(struct config_instance *configs, unsigned int config_size) {
    (void)configs;
    (void)config_size;
}

int thermal_client_config_set(struct config_instance *configs, unsigned int config_size) {
    (void)configs;
    (void)config_size;
    return 0;
}

int thermal_client_register_callback(char *client_name, int (*callback)(int, void *, void *),
                                     void *data) {
    (void)data;
    if (!client_name || !callback) {
        return -1;
    }
    /* Preserve legacy Sony behavior where audio spkr_protection stays disabled
     * without a Qualcomm thermal-engine daemon responding to callbacks. */
    if (strcmp(client_name, "spkr") == 0) {
        return 0;
    }
    return 1;
}

int thermal_client_request(char *client_name, int req_data) {
    (void)client_name;
    (void)req_data;
    return -1;
}

void thermal_client_unregister_callback(int client_cb_handle) {
    (void)client_cb_handle;
}

int thermal_bandwidth_client_request(char *client_name, int req_data) {
    (void)client_name;
    (void)req_data;
    return 0;
}

void thermal_bandwidth_client_cancel_request(char *client_name) {
    (void)client_name;
}
