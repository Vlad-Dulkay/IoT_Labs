# Laboratory №2

## Topic
Introduction to MQTT

## Objective
An introduction to the principles of the MQTT protocol, configuring the broker and clients, and exchanging messages via topics using an ESP32 microcontroller.

## Task Description
1. Set up the sample project, modify, compile and run
1. Add MQTT topics and send requests in JSON format (**independent work**):

## Components Used
1. 8×8 LED Dot Matrix 1588BS
1. ESP32S3-WROOM-1 microcontroller
1. Male-to-male jumper wires
1. Female-to-male jumper wires
1. Push button
1. 3 resistors (1 kΩ each)

## Set up the sample project. modify, compile and run
To set up the project, you need to:
1. Create sample project
1. Modify sample project
1. Go to the sdkconfig settings and change the following parameters:
```
WiFi SSID 
WiFi Password 
Broker URL -> `mqtt://******`, where `*` is the IP address of the access point
Frequency 1000 Hz
```
1. Set Espressif Device Target
1. Select Port to Use
1. Build, flash, monitor

## Independent work
Let's modify this project so that it sends its topics and output from the LED matrix to MQTT.

## Results

MQTT Explorer:
![mqtt](images/mqtt.png)

Logs:
```
TOPIC=Dulkay/LED
DATA={"shown":9}
I (1537863) mqtt_lab2: MQTT_EVENT_DATA
TOPIC=Dulkay/LED
DATA={"shown":5}
I (1537868) mqtt_lab2: MQTT_EVENT_PUBLISHED,  msg_id=38657
I (1537872) mqtt_lab2: MQTT_EVENT_DATA
TOPIC=Dulkay/LED
DATA={"shown":9}
I (1537879) mqtt_lab2: MQTT_EVENT_DATA
TOPIC=Dulkay/LED
DATA={"shown":6}
I (1537884) mqtt_lab2: MQTT_EVENT_PUBLISHED,  msg_id=25172
I (1537888) mqtt_lab2: MQTT_EVENT_DATA
```