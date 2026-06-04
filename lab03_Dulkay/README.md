# Laboratory №3

## Topic
Smart Lightbulb with ESP RainMaker

## Objective
Learn about how smart devices work and the configuration options of the Rainmaker framework based on the ESP32 microcontroller

## Task Description
1. Install Rainmaker
1. Set up the sample project
1. Modify, compile and run
1. Add three operating modes for the LED light (**independent work**):
    a) When it is dark, set the brightness to 100%
    b) When it is light out, set the brightness to 25%
    c) When lighting conditions are normal, do nothing

## Components Used
1. ESP32S3-WROOM-1 microcontroller
1. Resistor 10kΩ each
1. Photoresistor
1. Male-to-male jumper wires

## Installing Rainmaker
To install repo esp-rainmaker you need to use this command in terminal:
```
git clone --recursive https://github.com/espressif/esp-rainmaker.git
```
To install app use this links: 
[Android Play Store](https://play.google.com/store/apps/details?id=com.espressif.rainmaker)
[iOS App Store](https://apps.apple.com/us/app/esp-rainmaker/id1497491540?l=)

## Set up the sample project
To set up the project, you need to:
1. Copy the "led_light" folder, which can be found in the ESP-Rainmaker repo at the following path: `examples` -> `led_light`
1. Remove the **override_path** fields from the `idf_component.yml` file
1. Add more flash size (at least 4MB)
1. Make sure this option in the `sdkconfig` setting like that:
```
CONFIG_PARTITION_TABLE_CUSTOM = y
```
1. Build & Flash following this doc [ESP RainMaker Documentation](https://rainmaker.espressif.com/docs/get-started.html).
1.  Provisioning, which mean scan the **QR code** generated in the serial monitor using the RainMaker app.

## Modify, compile and run
In the `led_light` project example, we will modify the contents of the main folder as follows:
1. Create a folder named `lib_ADC` to support reading data from the analog pin.
1. In the `lib_ADC` folder, create the files `lib_adc.h` (configuration) and `lib_adc.c` (logic).
1. Modify the `CMakeLists.txt` file to include the new libraries and files in this project.
1. Modify the `app_main.c` file to transmit data read by the pin to the ESP-Rainmaker mobile app.
1. Configure the target using the **Set Espressif Device Target** tool, which is installed in **ESP-IDF**.
1. Configure the port using the **Select Port to Use tool**, which is installed in **ESP-IDF**.
1. Run the project by clicking **Build, Flash, and Monitor**.

## Independent work
Need to modify the lib_adc.c and app_main.c files.
lib_adc.c (logic):
```c
int lib_adc_get_light_mode(int adc_raw)
{
    if (adc_raw > LIGHT_THRESHOLD_BRIGHT) {
        return LIGHT_MODE_BRIGHT;
    } else if (adc_raw > LIGHT_THRESHOLD_DARK) {
        return LIGHT_MODE_NORMAL;
    } else {
        return LIGHT_MODE_DARK;
    }
}
```

app_main.c (report):
```c
int mode = lib_adc_get_light_mode(adc_raw);

    if (mode == prev_light_mode) {
        return;
    }
    prev_light_mode = mode;

    if (mode == LIGHT_MODE_DARK) {
        ESP_LOGI(TAG, "Dark (raw=%d) - brightness=100", adc_raw);
        app_light_set_brightness(100);
        esp_rmaker_param_update_and_report(
            esp_rmaker_device_get_param_by_name(light_device, ESP_RMAKER_DEF_BRIGHTNESS_NAME),
            esp_rmaker_int(100));
    } else if (mode == LIGHT_MODE_BRIGHT) {
        ESP_LOGI(TAG, "Very bright (raw=%d) - brightness=25", adc_raw);
        app_light_set_brightness(25);
        esp_rmaker_param_update_and_report(
            esp_rmaker_device_get_param_by_name(light_device, ESP_RMAKER_DEF_BRIGHTNESS_NAME),
            esp_rmaker_int(25));
    } else {
        ESP_LOGI(TAG, "Normal lighting (raw=%d) - user controls", adc_raw);
    }
```

## Results
Board:

![board](images/board.png)

App:

![app](images/app.png)

Bright:

![bri-25](images/bri-25.png)

Dark:

![bri-100](images/bri-100.png)

Logs:

```
I (995) network_prov_mgr: Provisioning started with service name : PROV_0c0f96 
I (1005) app_wifi: Provisioning started
I (1005) esp_rmaker_local: Event 1
I (1015) app_network: Scan this QR code from the ESP RainMaker phone app for Provisioning.
I (1015) QRCODE: Encoding below text with ECC LVL 0 & QR Code Version 5
I (1025) QRCODE: {"ver":"v1","name":"PROV_0c0f96","pop":"2db5be88","transport":"ble"}
                                      
  █▀▀▀▀▀█ ▀▀    ▀ ▀▄▄▀▄▀▀██ █▀▀▀▀▀█   
  █ ███ █ █▄ █▀█ ██▄▀   █▀▄ █ ███ █   
  █ ▀▀▀ █ ▀█▀▀▄ ▀▀▀█ █ ▄  ▀ █ ▀▀▀ █   
  ▀▀▀▀▀▀▀ ▀▄▀▄▀ █▄█▄▀ ▀ ▀▄▀ ▀▀▀▀▀▀▀   
  ▀▀▀▀▄▄▀▄█▄   ▄▄▀█▀██▄▀█▄█▀▄ ▀▀█▄█   
  ▀██▀▀▀▀█▀  ▄▄█▀ ▄▀█ ▀  ██▀ ▀▄▀▀▀▀   
  █▀█▀▀█▀▄ █▄█ ▀▄██▀█▄█ ▄█▄▀ █▀▄ ▀    
  ▀█ ▀ █▀▀█▄▄ █     ▄█ █ ▄ ▄  ▄ █ ▄   
    ▄▄ █▀▀ ▀█▀▄█ ▄▀▄▄ ▀▀▄▀█▄█▄█ █▀█   
  ████ ▄▀ █▀ ▀█▀▄█▄▄▀▄▄   ▄  ▀▀▄ ▀    
  █▀▄██▀▀███▄▀█▄▀▀█▀▄▄▀▀▀▀ █▄▄  █▀▄   
   ▄▄██ ▀▀ ▄▄▀▀▄  █   ▀ ██ ▄▄▄ █▀ █   
  ▀ ▀ ▀▀▀▀▄█▄▄█▀██▄▀▀▄▄   █▀▀▀█▀ ▄▀   
  █▀▀▀▀▀█   ▀█ ▀█ ▀ █▀ █▀▄█ ▀ █ █     
  █ ███ █ ▄██  █▀▄▀   ▄▀▀▀▀█▀▀▀ ▀█▀   
  █ ▀▀▀ █ █ █▄▄▀▄▀▄█▀▄▀▀  ▀ █▀▄█▀▀▄   
  ▀▀▀▀▀▀▀ ▀▀▀▀▀ ▀  ▀▀  ▀ ▀ ▀▀ ▀ ▀    
  
I (1225) app_network: If QR code is not visible, copy paste the below URL in a browser.
https://rainmaker.espressif.com/qrcode.html?data={"ver":"v1","name":"PROV_0c0f96","pop":"2db5be88","transport":"ble"}
I (1235) app_network: Provisioning will auto stop after 30 minute(s).
---
I (682315) esp_rmaker_param: Reporting params: {"Light":{"AmbientLight":1159}}
I (682325) app_main: Dark (raw=1159) - brightness=100
I (682325) esp_rmaker_param: Reporting params: {"Light":{"Brightness":100}}
I (687315) lib_adc: LDR raw=2974
---
 I (732315) esp_rmaker_param: Reporting params: {"Light":{"AmbientLight":4053}}
I (732325) app_main: Very bright (raw=4053) - brightness=25
I (732325) esp_rmaker_param: Reporting params: {"Light":{"Brightness":25}}
I (737315) lib_adc: LDR raw=2938
```