# ESP32 Touch-to-Telegram Notification System using n8n 

This project demonstrates how to use an ESP32 microcontroller to trigger a Telegram notification via an n8n webhook when a capacitive touch sensor is activated. It is built using PlatformIO and the Arduino framework.

## 🚀 Features
- **Touch Detection:** Uses the ESP32's built-in capacitive touch sensor (GPIO 4).
- **Visual Feedback:** Flashes the onboard Blue LED (GPIO 2) when touched.
- **Webhook Integration:** Sends an HTTP GET request to a local n8n server.
- **Debouncing:** Includes logic to prevent multiple triggers from a single touch event.

## 🛠 Hardware Requirements
- **ESP32 Development Board** (e.g., DOIT ESP32 DEVKIT V1)
- Micro USB Cable

## 💻 Software Prerequisites
- [PlatformIO](https://platformio.org/) (IDE Extension or CLI)
- [n8n](https://n8n.io/) (Self-hosted via Docker or Desktop)
- [Telegram](https://telegram.org/) (Bot Token & Chat ID)

## ⚙️ Setup & Configuration

### 1. n8n Workflow
1.  **Create a Webhook Node:**
    *   **HTTP Method:** `GET`
    *   **Authentication:** None
    *   **Path:** Copy the path ID (e.g., `aad3060d-62f7...`)
2.  **Create a Telegram Node:**
    *   Connect it to the Webhook node.
    *   Configure your Bot Token and Chat ID.
    *   Set the text to send (e.g., "⚠️ ESP32 Sensor Touched!").
3.  **Activate Workflow:** Toggle the switch in the top-right corner of the n8n editor to **Active**.

### 2. ESP32 Firmware
1.  Clone this repository.
2.  Open `src/main.cpp`.
3.  **WiFi Configuration:** Update `ssid` and `password` with your network credentials.
    ```cpp
    const char* ssid = "YOUR_WIFI_SSID";
    const char* password = "YOUR_WIFI_PASSWORD";
    ```
4.  **n8n Configuration:** Update `n8nWebhookUrl` with your **computer's local IP address**.
    *   ⚠️ **Do not use `localhost`**. The ESP32 cannot see `localhost` on your computer.
    *   Find your IP using `ip addr` (Linux/Mac) or `ipconfig` (Windows).
    ```cpp
    // Example
    const char* n8nWebhookUrl = "http://192.168.1.100:5678/webhook/YOUR-WEBHOOK-ID";
    ```

## 📦 Build & Upload

1.  Connect your ESP32 to your computer via USB.
2.  Open a terminal in the project root.
3.  **Build and Upload:**
    ```bash
    pio run -t upload
    ```
4.  **Monitor Serial Output:**
    ```bash
    pio device monitor
    ```
5.  **(Optional) This command will upload and open monitor:**
    ```bash
    pio run -t upload -t monitor
    ```

## 🔍 Troubleshooting

| Issue | Solution |
| :--- | :--- |
| **HTTP 404 Error** | Ensure your n8n workflow is set to **Active**. Webhooks don't work in "Production" URL mode unless active. |
| **Connection Failed** | Verify you are using your computer's LAN IP (e.g., `192.168.x.x`), not `localhost`. Check firewall settings for port 5678. |
| **False Triggers** | Lower the `threshold` value in `main.cpp`. |
| **No Trigger** | Raise the `threshold` value in `main.cpp`. |
