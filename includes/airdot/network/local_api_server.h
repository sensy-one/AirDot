#pragma once

#include <esp_http_server.h>
#include "esphome/core/hal.h"
#include "esphome/core/log.h"
#include "local_api_endpoint.h"
#include "local_sensor_api.h"

namespace AirDot::local_api {

inline esp_err_t serve_sensors(httpd_req_t *request) {
  const std::string body = sensors_json();
  httpd_resp_set_type(request, "application/json");
  httpd_resp_set_hdr(request, "Cache-Control", "no-store");
  return httpd_resp_send(request, body.data(), body.size());
}

inline void set_server_enabled(bool enabled) {
  static httpd_handle_t server = nullptr;
  static uint32_t last_attempt_ms = 0;
  static bool retry_pending = false;
  if (!enabled) {
    if (server != nullptr) {
      httpd_stop(server);
      server = nullptr;
    }
    retry_pending = false;
    return;
  }
  const uint32_t now = esphome::millis();
  if (server != nullptr || (retry_pending && now - last_attempt_ms < 10000U))
    return;

  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  config.server_port = PORT;
  config.ctrl_port = ESP_HTTPD_DEF_CTRL_PORT + 1;
  config.max_open_sockets = 2;
  config.max_uri_handlers = 1;
  config.lru_purge_enable = true;
  config.recv_wait_timeout = 2;
  config.send_wait_timeout = 2;
  httpd_handle_t candidate = nullptr;
  esp_err_t error = httpd_start(&candidate, &config);
  if (error == ESP_OK) {
    httpd_uri_t route{};
    route.uri = SENSORS_PATH;
    route.method = HTTP_GET;
    route.handler = serve_sensors;
    error = httpd_register_uri_handler(candidate, &route);
    if (error == ESP_OK) {
      server = candidate;
      retry_pending = false;
      return;
    }
    httpd_stop(candidate);
  }
  ESP_LOGW("local_api", "Could not start sensor HTTP server: %s", esp_err_to_name(error));
  last_attempt_ms = now;
  retry_pending = true;
}

}
