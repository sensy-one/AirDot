#pragma once

#include <cmath>
#include <cstdint>
#include <string>

#include "classification.h"
#include "esphome/components/json/json_util.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/core/hal.h"
#include "esphome/core/helpers.h"

namespace AirDot::local_api {

struct Reading {
  float value{NAN};
  uint64_t sampled_at_ms{0};

  float current(uint64_t now_ms) const {
    return now_ms - sampled_at_ms < 10000 ? value : NAN;
  }
};

struct Measurements {
  Reading co2, temperature, humidity, pressure, illuminance;
  Reading pm1, pm25, pm4, pm10, voc, nox;
};

inline Measurements measurements;
inline esphome::Mutex measurements_mutex;

inline void watch(esphome::sensor::Sensor &sensor, Reading &reading, uint64_t valid_after_ms = 0) {
  sensor.add_on_state_callback([&reading, valid_after_ms](float value) {
    const uint64_t now_ms = esphome::millis_64();
    if (now_ms < valid_after_ms)
      return;
    esphome::LockGuard guard(measurements_mutex);
    reading = {value, now_ms};
  });
}

inline float in_range(float value, float minimum, float maximum) {
  return value >= minimum && value <= maximum ? value : NAN;
}

inline std::string sensors_json() {
  Measurements samples;
  {
    esphome::LockGuard guard(measurements_mutex);
    samples = measurements;
  }
  const uint64_t now_ms = esphome::millis_64();
  esphome::json::JsonBuilder json;
  JsonObject sensors = json.root()["sensors"].to<JsonObject>();
  auto put = [&](const char *key, float value) {
    if (std::isfinite(value))
      sensors[key] = value;
    else
      sensors[key] = nullptr;
  };
  auto put_metric = [&](const char *key, AirQualityMetric metric, const Reading &sample) {
    put(key, sanitized_air_quality_metric_value(metric, sample.current(now_ms)));
  };
  put_metric("co2_ppm", AirQualityMetric::CO2, samples.co2);
  put("temperature_c", in_range(samples.temperature.current(now_ms), -40.0f, 85.0f));
  put("humidity_pct", in_range(samples.humidity.current(now_ms), 0.0f, 100.0f));
  put("pressure_hpa", in_range(samples.pressure.current(now_ms), 30000.0f, 120000.0f) / 100.0f);
  const float lux = samples.illuminance.current(now_ms);
  put("illuminance_lx", lux >= 0.0f ? lux : NAN);
  put_metric("pm1_ug_m3", AirQualityMetric::PM1, samples.pm1);
  put_metric("pm2_5_ug_m3", AirQualityMetric::PM25, samples.pm25);
  put_metric("pm4_ug_m3", AirQualityMetric::PM4, samples.pm4);
  put_metric("pm10_ug_m3", AirQualityMetric::PM10, samples.pm10);
  put_metric("voc_index", AirQualityMetric::VOC, samples.voc);
  put_metric("nox_index", AirQualityMetric::NOX, samples.nox);
  return json.serialize();
}

}
