# Laboratory №4

## Topic
Introduction to an HTTP Server Based on the ESP32 Microcontroller

## Objective
Learn about the principles of an HTTP server based on the ESP32 microcontroller, how to configure a web interface for data exchange, and its practical application in embedded systems.

## Task Description
1. Set up the sample project. modify, compile and run
1. Add LED control (**independent work**):

## Components Used
1. ESP32S3-WROOM-1 microcontroller

## Set up the sample project. modify, compile and run
To set up the project, you need to:
1. Create the project `esp-idf wifi->get_started->softAP` 
1. Create the project `esp-idf wifi->http_server->restful_server`
1. Copy `rest_server.c` from the `restful_server` project to the `softAP project`
1. Copy the `front` folder from the `restful_server` project to the `softAP project`
1. In the console, navigate to `front\web-demo` and enter the following command (to create the dist):
```
npm install
npm run build
```
1. Copy `partition_example.csv` from the `restful_server` project to the `softAP` project
1. Modify `main/CmakeList.txt`
1. Modify `Kconfig.projbuild`
1. Modify `softap_example_main.c`
1. Go to the sdkconfig settings and change the following parameters:
```
WiFi SSID 
WiFi Password 
Set SPIFFS Maximum Name Length to 64
Website deploy mode -> Deploy website to SPI Nor FLASH
Partition Table -> Custom partition table
Custom partition CSV file -> partitions_example.csv
Flash size 8MB
```
1. Set Espressif Device Target
1. Select Port to Use
1. Build, flash, monitor

## Independent work
Modify `main/idf_component.yml` to support `led_strip`:
```
dependencies:
  espressif/esp_wifi_remote:
    version: ">=0.10,<2.0"
    rules:
      - if: "target in [esp32p4, esp32h2]"
  espressif/esp_hosted:
    version: "~2"
    rules:
      - if: "target in [esp32p4, esp32h2]"
  espressif/led_strip:
    version: ">=2.0.0"
```

Modify rest_server.c:
```c
#include "led_strip.h"

#define LED_STRIP_GPIO 48
#define LED_STRIP_LED_COUNT 1

static led_strip_handle_t led_strip = NULL;
// -----
ESP_LOGI(REST_TAG, "Light control: red = %d, green = %d, blue = %d", red, green, blue);
if (led_strip) {
    led_strip_set_pixel(led_strip, 0, red, green, blue);
    led_strip_refresh(led_strip);
	
}
/* Initialize LED strip */
led_strip_config_t strip_config = {
    .strip_gpio_num = LED_STRIP_GPIO,
    .max_leds = LED_STRIP_LED_COUNT,
};
led_strip_rmt_config_t rmt_config = {
    .resolution_hz = 10 * 1000 * 1000,
};
led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip);
led_strip_clear(led_strip);
```

## Results

Web-site:
![site](images/site.png)

LED control:
![led-site](images/led-site.png)

![led](images/led.png)

Logs:
```
I (567) wifi:mode : softAP (48:ca:43:af:1f:35)
I (617) wifi:Total power save buffer number: 16
I (617) wifi:Init max length of beacon: 752/752
I (617) wifi:Init max length of beacon: 752/752
I (617) wifi softAP: wifi_init_softap finished. SSID:myssid password:12345678 channel:1
I (617) esp_netif_lwip: DHCP server started on interface WIFI_AP_DEF with IP: 192.168.4.1
I (747) wifi softAP: Partition size: total: 1920401, used: 1743697
I (757) esp-rest: Starting HTTP Server
I (757) main_task: Returned from app_main()
I (89757) esp-rest: File sending complete
I (90247) esp-rest: File sending complete
I (90267) esp-rest: File sending complete
I (90947) esp-rest: File sending complete
I (91217) esp-rest: File sending complete
I (156537) esp-rest: Light control: red = 0, green = 0, blue = 255
```
