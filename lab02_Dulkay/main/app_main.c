#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <inttypes.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "sdkconfig.h"
#include "esp_system.h"
#include "nvs_flash.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "protocol_examples_common.h"
#include "esp_log.h"
#include "mqtt_client.h"
#include "cJSON.h"

static const char *TAG = "mqtt_lab2";

#define ROWS   5
#define COLS   3
#define DIGITS 10

#define GPIO_BUTTON 10

static const gpio_num_t row_pins[ROWS] = {
    GPIO_NUM_8,  // row 0  → physical row 2 in the matrix
    GPIO_NUM_3,  // row 1  → physical row 3 in the matrix
    GPIO_NUM_4,  // row 2  → physical row 4 in the matrix
    GPIO_NUM_5,  // row 3  → physical row 5 in the matrix
    GPIO_NUM_6   // row 4  → physical row 6 in the matrix
};

static const gpio_num_t col_pins[COLS] = {
    GPIO_NUM_15, // col 0 → physical col 3
    GPIO_NUM_16, // col 1 → physical col 4
    GPIO_NUM_17  // col 2 → physical col 5
};

static const uint8_t variant = 3;

static const uint8_t digits[DIGITS][ROWS][COLS] = {
    { {0,0,0},{0,1,0},{0,1,0},{0,1,0},{0,0,0} }, // 0
    { {1,1,0},{1,0,0},{0,1,0},{1,1,0},{1,1,0} }, // 1
    { {0,0,0},{1,1,0},{0,0,0},{0,1,1},{0,0,0} }, // 2
    { {0,0,0},{1,1,0},{0,0,0},{1,1,0},{0,0,0} }, // 3
    { {0,1,0},{0,1,0},{0,0,0},{1,1,0},{1,1,0} }, // 4
    { {0,0,0},{0,1,1},{0,0,0},{1,1,0},{0,0,0} }, // 5
    { {0,0,0},{0,1,1},{0,0,0},{0,1,0},{0,0,0} }, // 6
    { {0,0,0},{1,1,0},{1,1,0},{1,1,0},{1,1,0} }, // 7
    { {0,0,0},{0,1,0},{0,0,0},{0,1,0},{0,0,0} }, // 8
    { {0,0,0},{0,1,0},{0,0,0},{1,1,0},{0,0,0} }  // 9
};

static volatile bool running = false;
static esp_mqtt_client_handle_t mqtt_client = NULL;

static void publish_button_state(bool state)
{
    if (mqtt_client == NULL) return;

    cJSON *root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "state", state ? "ON" : "OFF");
    char *json_str = cJSON_PrintUnformatted(root);

    if (json_str) {
        int msg_id = esp_mqtt_client_publish(
            mqtt_client, "Dulkay/button", json_str, 0, 1, 0);
        ESP_LOGI(TAG, "Published Dulkay/button: %s  (msg_id=%d)", json_str, msg_id);
        free(json_str);
    }
    cJSON_Delete(root);
}

static void publish_led_digit(int digit)
{
    if (mqtt_client == NULL) return;

    cJSON *root = cJSON_CreateObject();
    cJSON_AddNumberToObject(root, "shown", digit);
    char *json_str = cJSON_PrintUnformatted(root);

    if (json_str) {
        int msg_id = esp_mqtt_client_publish(
            mqtt_client, "Dulkay/LED", json_str, 0, 1, 0);
        ESP_LOGI(TAG, "Published Dulkay/LED: %s  (msg_id=%d)", json_str, msg_id);
        free(json_str);
    }
    cJSON_Delete(root);
}

static void print_led(const uint8_t pattern[ROWS][COLS])
{
    for (int i = 0; i < ROWS; i++) {
        gpio_set_level(row_pins[i], 1);
        for (int j = 0; j < COLS; j++) {
            gpio_set_level(col_pins[j], pattern[i][j]);
        }
        vTaskDelay(pdMS_TO_TICKS(3));
        gpio_set_level(row_pins[i], 0);
    }
}

static void task_LED(void *pvParameters)
{
    bool is_variant_shown = false;
    int  last_published_digit = -1;

    while (1) {
        if (!running) {
            for (int d = 0; d < DIGITS; d++) {
                for (int t = 0; t < 100; t++) {
                    print_led(digits[d]);

                    if (t == 0) {
                        printf("Number %d is shown\n", d);
                        if (last_published_digit != d) {
                            publish_led_digit(d);
                            last_published_digit = d;
                        }
                    }

                    if (running) break;
                }
                if (running) break;
                is_variant_shown = false;
            }
        } else {
            print_led(digits[variant]);

            if (!is_variant_shown) {
                printf("Number %d is shown\n", variant);
                if (last_published_digit != variant) {
                    publish_led_digit(variant);
                    last_published_digit = variant;
                }
                is_variant_shown = true;
            }
        }
    }
}

// Task: Button
// Detects when the button is released (rising edge from PULLUP).
// Switches from running to publish_button_state()
static void task_button(void *pvParameters)
{
    int last_state = 1;

    while (1) {
        int current_state = gpio_get_level(GPIO_BUTTON);

        // rising edge the button is released after being pressed
        if (current_state == 1 && last_state == 0) {
            running = !running;
            printf("Button pressed. Running state: %s\n", running ? "ON" : "OFF");
            publish_button_state(running);
        }

        last_state = current_state;
        vTaskDelay(pdMS_TO_TICKS(50)); // debounce 50 мс
    }
}


// MQTT event handler
static void log_error_if_nonzero(const char *message, int error_code)
{
    if (error_code != 0) {
        ESP_LOGE(TAG, "Last error %s: 0x%x", message, error_code);
    }
}

static void mqtt_event_handler(void *handler_args,
                                esp_event_base_t base,
                                int32_t event_id,
                                void *event_data)
{
    esp_mqtt_event_handle_t event  = event_data;
    esp_mqtt_client_handle_t client = event->client;
    int msg_id;

    switch ((esp_mqtt_event_id_t)event_id) {

    case MQTT_EVENT_CONNECTED:
        ESP_LOGI(TAG, "MQTT_EVENT_CONNECTED");

        msg_id = esp_mqtt_client_subscribe(client, "Dulkay/button", 1);
        ESP_LOGI(TAG, "Subscribed Dulkay/button, msg_id=%d", msg_id);

        msg_id = esp_mqtt_client_subscribe(client, "Dulkay/LED", 1);
        ESP_LOGI(TAG, "Subscribed Dulkay/LED,    msg_id=%d", msg_id);
        break;

    case MQTT_EVENT_DISCONNECTED:
        ESP_LOGI(TAG, "MQTT_EVENT_DISCONNECTED");
        break;

    case MQTT_EVENT_SUBSCRIBED:
        ESP_LOGI(TAG, "MQTT_EVENT_SUBSCRIBED, msg_id=%d", event->msg_id);
        break;

    case MQTT_EVENT_UNSUBSCRIBED:
        ESP_LOGI(TAG, "MQTT_EVENT_UNSUBSCRIBED, msg_id=%d", event->msg_id);
        break;

    case MQTT_EVENT_PUBLISHED:
        ESP_LOGI(TAG, "MQTT_EVENT_PUBLISHED,  msg_id=%d", event->msg_id);
        break;

    case MQTT_EVENT_DATA:
        ESP_LOGI(TAG, "MQTT_EVENT_DATA");
        printf("TOPIC=%.*s\r\n", event->topic_len, event->topic);
        printf("DATA=%.*s\r\n",  event->data_len,  event->data);
        break;

    case MQTT_EVENT_ERROR:
        ESP_LOGI(TAG, "MQTT_EVENT_ERROR");
        if (event->error_handle->error_type == MQTT_ERROR_TYPE_TCP_TRANSPORT) {
            log_error_if_nonzero("esp-tls",            event->error_handle->esp_tls_last_esp_err);
            log_error_if_nonzero("tls stack",           event->error_handle->esp_tls_stack_err);
            log_error_if_nonzero("transport sock errno",event->error_handle->esp_transport_sock_errno);
            ESP_LOGI(TAG, "Last errno string (%s)",
                     strerror(event->error_handle->esp_transport_sock_errno));
        }
        break;

    default:
        ESP_LOGI(TAG, "Other event id: %d", event->event_id);
        break;
    }
}

static void mqtt_app_start(void)
{
    esp_mqtt_client_config_t mqtt_cfg = {
        .broker.address.uri = CONFIG_BROKER_URL,
    };

    mqtt_client = esp_mqtt_client_init(&mqtt_cfg);
    esp_mqtt_client_register_event(mqtt_client, ESP_EVENT_ANY_ID,
                                   mqtt_event_handler, NULL);
    esp_mqtt_client_start(mqtt_client);
}

void app_main(void)
{
    ESP_LOGI(TAG, "[APP] Startup..");
    ESP_LOGI(TAG, "[APP] Free memory: %" PRIu32 " bytes", esp_get_free_heap_size());
    ESP_LOGI(TAG, "[APP] IDF version: %s", esp_get_idf_version());

    gpio_reset_pin(GPIO_BUTTON);
    gpio_set_direction(GPIO_BUTTON, GPIO_MODE_INPUT);
    gpio_set_pull_mode(GPIO_BUTTON, GPIO_PULLUP_ONLY);

    for (int i = 0; i < ROWS; i++) {
        gpio_config_t cfg = {
            .pin_bit_mask  = (1ULL << row_pins[i]),
            .mode          = GPIO_MODE_OUTPUT,
            .pull_up_en    = GPIO_PULLUP_DISABLE,
            .pull_down_en  = GPIO_PULLDOWN_DISABLE,
            .intr_type     = GPIO_INTR_DISABLE,
        };
        gpio_config(&cfg);
    }

    for (int j = 0; j < COLS; j++) {
        gpio_config_t cfg = {
            .pin_bit_mask  = (1ULL << col_pins[j]),
            .mode          = GPIO_MODE_OUTPUT,
            .pull_up_en    = GPIO_PULLUP_DISABLE,
            .pull_down_en  = GPIO_PULLDOWN_DISABLE,
            .intr_type     = GPIO_INTR_DISABLE,
        };
        gpio_config(&cfg);
    }

    esp_log_level_set("*",           ESP_LOG_INFO);
    esp_log_level_set("mqtt_client", ESP_LOG_VERBOSE);
    esp_log_level_set(TAG,           ESP_LOG_VERBOSE);

    ESP_ERROR_CHECK(nvs_flash_init());
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    ESP_ERROR_CHECK(example_connect());

    mqtt_app_start();

    xTaskCreate(task_LED,    "LED Task",    4096, NULL, 1, NULL);
    xTaskCreate(task_button, "Button Task", 4096, NULL, 1, NULL);
}