/*
 * Robot Factory: Evolution (RBF2) - Classroom FPV Camera Firmware
 * Board: AI Thinker ESP32-CAM (OV2640)
 *
 * Designed for 16 simultaneous robots in one classroom with NO router:
 *   1. Change ONLY ROBOT_ID below (1 to 16).
 *   2. Automatically creates Wi-Fi "FPV_01" .. "FPV_16" (pass: 12345678, IP: 192.168.4.1).
 *   3. Spreads cameras across 4 non-overlapping EU 2.4 GHz channels (1, 5, 9, 13).
 *   4. Lowers Wi-Fi TX power (8.5 dBm) to prevent cross-room interference & brownouts.
 *   5. Streams smooth QVGA MJPEG at http://192.168.4.1:81/stream
 *   6. Controls onboard LED headlight at http://192.168.4.1/flash?on=1 (or 0)
 *
 * Arduino IDE Settings:
 *   - Board: "AI Thinker ESP32-CAM"
 *   - Partition Scheme: "Huge APP (3MB No OTA/1MB SPIFFS)"
 *   - PSRAM: "Enabled"
 */

#include "esp_camera.h"
#include <WiFi.h>
#include "esp_http_server.h"
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"
#include "cockpit_html.h"

// ================= STUDENT CONFIGURATION =================
#define ROBOT_ID 1          // Change to your robot number (1 .. 16)
#define WIFI_PASS "12345678"
// =========================================================

// AI-Thinker ESP32-CAM Pinout
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22
#define FLASH_LED_PIN      4

#define PART_BOUNDARY "123456789000000000000987654321"
static const char* STREAM_CONTENT_TYPE = "multipart/x-mixed-replace;boundary=" PART_BOUNDARY;
static const char* STREAM_BOUNDARY     = "\r\n--" PART_BOUNDARY "\r\n";
static const char* STREAM_PART         = "Content-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n";

httpd_handle_t stream_httpd = NULL;
httpd_handle_t control_httpd = NULL;

static esp_err_t stream_handler(httpd_req_t *req) {
  camera_fb_t *fb = NULL;
  esp_err_t res = ESP_OK;
  char part_buf[64];

  httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");
  res = httpd_resp_set_type(req, STREAM_CONTENT_TYPE);
  if (res != ESP_OK) return res;

  while (true) {
    fb = esp_camera_fb_get();
    if (!fb) {
      Serial.println("Camera capture failed");
      res = ESP_FAIL;
      break;
    }

    size_t hlen = snprintf(part_buf, sizeof(part_buf), STREAM_PART, fb->len);
    res = httpd_resp_send_chunk(req, STREAM_BOUNDARY, strlen(STREAM_BOUNDARY));
    if (res == ESP_OK) res = httpd_resp_send_chunk(req, part_buf, hlen);
    if (res == ESP_OK) res = httpd_resp_send_chunk(req, (const char *)fb->buf, fb->len);

    esp_camera_fb_return(fb);
    if (res != ESP_OK) break;

    // ~25-30 FPS low-latency stream (small HQVGA frames keep 2.4 GHz clean)
    delay(25);
  }
  return res;
}

static esp_err_t index_handler(httpd_req_t *req) {
  httpd_resp_set_type(req, "text/html; charset=utf-8");
  return httpd_resp_send(req, COCKPIT_HTML, HTTPD_RESP_USE_STRLEN);
}

static esp_err_t flash_handler(httpd_req_t *req) {
  char query[32];
  int led_on = 0;
  if (httpd_req_get_url_query_str(req, query, sizeof(query)) == ESP_OK) {
    char val[8];
    if (httpd_query_key_value(query, "on", val, sizeof(val)) == ESP_OK) {
      led_on = atoi(val);
    }
  }
  digitalWrite(FLASH_LED_PIN, led_on ? HIGH : LOW);
  httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");
  httpd_resp_set_type(req, "text/plain");
  return httpd_resp_send(req, led_on ? "FLASH_ON" : "FLASH_OFF", HTTPD_RESP_USE_STRLEN);
}

void startCameraServers() {
  httpd_config_t ctrl_cfg = HTTPD_DEFAULT_CONFIG();
  ctrl_cfg.server_port = 80;
  httpd_uri_t index_uri = {
    .uri       = "/",
    .method    = HTTP_GET,
    .handler   = index_handler,
    .user_ctx  = NULL
  };
  httpd_uri_t flash_uri = {
    .uri       = "/flash",
    .method    = HTTP_GET,
    .handler   = flash_handler,
    .user_ctx  = NULL
  };
  if (httpd_start(&control_httpd, &ctrl_cfg) == ESP_OK) {
    httpd_register_uri_handler(control_httpd, &index_uri);
    httpd_register_uri_handler(control_httpd, &flash_uri);
  }

  httpd_config_t stream_cfg = HTTPD_DEFAULT_CONFIG();
  stream_cfg.server_port = 81;
  stream_cfg.ctrl_port   = 32769;
  httpd_uri_t stream_uri = {
    .uri       = "/stream",
    .method    = HTTP_GET,
    .handler   = stream_handler,
    .user_ctx  = NULL
  };
  if (httpd_start(&stream_httpd, &stream_cfg) == ESP_OK) {
    httpd_register_uri_handler(stream_httpd, &stream_uri);
  }
}

void setup() {
  // Disable brownout reset detector during initial Wi-Fi TX calibration spike
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);

  Serial.begin(115200);
  pinMode(FLASH_LED_PIN, OUTPUT);
  digitalWrite(FLASH_LED_PIN, LOW);

  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer   = LEDC_TIMER_0;
  config.pin_d0       = Y2_GPIO_NUM;
  config.pin_d1       = Y3_GPIO_NUM;
  config.pin_d2       = Y4_GPIO_NUM;
  config.pin_d3       = Y5_GPIO_NUM;
  config.pin_d4       = Y6_GPIO_NUM;
  config.pin_d5       = Y7_GPIO_NUM;
  config.pin_d6       = Y8_GPIO_NUM;
  config.pin_d7       = Y9_GPIO_NUM;
  config.pin_xclk     = XCLK_GPIO_NUM;
  config.pin_pclk     = PCLK_GPIO_NUM;
  config.pin_vsync    = VSYNC_GPIO_NUM;
  config.pin_href     = HREF_GPIO_NUM;
  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn     = PWDN_GPIO_NUM;
  config.pin_reset    = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;

  // Low-latency HQVGA (240x176) + single buffer = zero stale-frame lag!
  config.frame_size   = FRAMESIZE_HQVGA;
  config.jpeg_quality = 18;
  config.fb_count     = 1;
  config.grab_mode    = CAMERA_GRAB_LATEST;

  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x\n", err);
    return;
  }

  // Fix upside-down orientation directly on OV2640 sensor (vflip only, no mirror)
  sensor_t * s = esp_camera_sensor_get();
  if (s) {
    s->set_vflip(s, 1);
    s->set_hmirror(s, 0);
  }

  // Spread 16 robots evenly across channels 1, 5, 9, 13
  char ssid[20];
  snprintf(ssid, sizeof(ssid), "FPV_%02d", ROBOT_ID);
  int channel = ((ROBOT_ID - 1) % 4) * 4 + 1;

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, WIFI_PASS, channel, 0, 1); // max 1 client per camera
  WiFi.setTxPower(WIFI_POWER_8_5dBm);          // low power = less interference + fewer brownouts

  startCameraServers();

  Serial.println("=== FPV CAMERA READY ===");
  Serial.printf("Wi-Fi SSID  : %s\n", ssid);
  Serial.printf("Password    : %s\n", WIFI_PASS);
  Serial.printf("Channel     : %d\n", channel);
  Serial.print ("Cockpit URL : http://");
  Serial.println(WiFi.softAPIP());
  Serial.print ("Stream URL  : http://");
  Serial.print (WiFi.softAPIP());
  Serial.println(":81/stream");
}

void loop() {
  delay(1000);
}
