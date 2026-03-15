# ESP32-CAM Web-Controlled Servo

## Project Description
This project hosts a web interface directly on an ESP32-CAM module to stream live video and remotely control a connected SG90 servo motor (180 degrees) from a smartphone or computer without requiring an external internet connection or WiFi router. The ESP32-CAM configures itself as a standalone Access Point (AP), generating its own WiFi network that you can connect to natively.

## Hardware Wiring and Diagram

The ESP32-CAM has a limited number of GPIO pins available since many are used internally by the camera and SD card reader. The **SG90 Servo**'s PWM signal pin is implemented on **GPIO 14**. 

**Important:** Both the ESP32-CAM's camera and the servo motor can draw significant peak currents. Do not power the servo from the ESP32-CAM's 3.3V pin or small data 5V pins alone. Provide a strong 5V source to both modules as seen below, bridging all grounds.

```mermaid
graph LR
    subgraph Power Supply
        VCC[5V Power / VCC]
        GND[Common Ground / GND]
    end

    subgraph ESP32-CAM
        ESP_5V[5V IN]
        ESP_GND[GND]
        ESP_14[GPIO 14]
    end

    subgraph SG90 Servo
        SRV_PWR[VCC / Red Wire]
        SRV_GND[GND / Brown Wire]
        SRV_SIG[Signal / Orange Wire]
    end

    VCC --> ESP_5V
    VCC --> SRV_PWR
    GND --> ESP_GND
    GND --> SRV_GND
    ESP_14 --> SRV_SIG
```

## Flashing Instructions (Build & Load)

1. **Connect the Programmer (YP-05 / FTDI)**  
   To program the code onto the ESP32-CAM, connect the YP-05 pins:
   - YP-05 `5V`  →  ESP32-CAM `5V`
   - YP-05 `GND` →  ESP32-CAM `GND`
   - YP-05 `TX`  →  ESP32-CAM `U0R` (RX)
   - YP-05 `RX`  →  ESP32-CAM `U0T` (TX)
2. **Enter Download Mode**  
   **Crucial Step:** You must bridge / short **GPIO 0 to GND** on the ESP32-CAM *before* supplying power. This forces the device into the bootloader to accept new code.
3. **Upload via PlatformIO**  
   - Open this repository folder (`fusion-sun`) in VS Code with the PlatformIO extension active.
   - Click the PlatformIO **Upload** button (the right arrow `→` on the bottom taskbar).
   - Wait for the project libraries to build and flash over the serial connection.

## How to Run

1. **Reset into Run Mode**  
   After the upload finishes successfully, **disconnect GPIO 0 from GND**. Restart the ESP32-CAM by briefly removing and reconnecting power (or hitting the physical RST button).
2. **Connect to the Network**  
   On your phone or computer, open the WiFi settings and connect to the ESP32-CAM's network:
   - **SSID**: `ESP32-CAM-Car`
   - **Password**: `password123`
3. **Open the Web Interface**  
   Once connected, open any web browser (Chrome, Safari, etc.) and browse to the default IP address:  
   `http://192.168.4.1`

The sleek dashboard will load instantly, displaying a high-framerate MJPEG stream from the camera and a responsive slider to manually steer your servo!

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
