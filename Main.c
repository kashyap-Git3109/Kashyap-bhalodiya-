#include <stdio.h>
#include <string.h>
#include "esp_http_client.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

float temperature = 25.5;
float humidity = 60.2;

/* ================= SENSOR NODE ================= */
void sensor_node(float *temp, float *hum)
{
    *temp = 25.5;
    *hum = 60.2;

    printf("[Sensor Node] Temp: %.2f, Humidity: %.2f\n", *temp, *hum);
}

/* ================= HTTP SEND ================= */
void send_to_cloud(float temp, float hum)
{
    char post_data[100];

    sprintf(post_data,
            "{\"temperature\": %.2f, \"humidity\": %.2f}",
            temp, hum);

    esp_http_client_config_t config = {
        .url = "https://httpbin.org/post",   // Dummy API
        .method = HTTP_METHOD_POST,
    };

    esp_http_client_handle_t client = esp_http_client_init(&config);

    esp_http_client_set_header(client, "Content-Type", "application/json");
    esp_http_client_set_post_field(client, post_data, strlen(post_data));

    esp_err_t err = esp_http_client_perform(client);

    if (err == ESP_OK)
    {
        printf("[Gateway] Data sent to cloud successfully\n");
    }
    else
    {
        printf("[Gateway] Failed to send data\n");
    }

    esp_http_client_cleanup(client);
}

/* ================= CLOUD COMMAND ================= */
int get_command_from_cloud()
{
    // Simulated cloud response
    printf("[Cloud] Command: Relay ON\n");
    return 1;   // 1 = ON, 0 = OFF
}

/* ================= RELAY NODE ================= */
void relay_node(int command)
{
    if (command)
        printf("[Relay Node] Relay ON\n");
    else
        printf("[Relay Node] Relay OFF\n");
}

/* ================= MAIN ================= */
void app_main(void)
{
    float temp, hum;
    int command;

    printf("===== BLE Mesh IoT Simulation Start =====\n");

    while (1)
    {
        /* Sensor Node */
        sensor_node(&temp, &hum);

        /* Simulated BLE Mesh Transfer */
        printf("[Mesh] Sending data to Gateway...\n");

        /* Gateway Node */
        printf("[Gateway] Received Data\n");

        send_to_cloud(temp, hum);

        /* Receive command from cloud */
        command = get_command_from_cloud();

        printf("[Mesh] Sending command to Relay Node...\n");

        /* Relay Node */
        relay_node(command);

        printf("----------------------------------------\n");

        vTaskDelay(3000 / portTICK_PERIOD_MS);  // 3 sec delay
    }
}
